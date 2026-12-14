"""Cross-check a finished input replay against the cartridge's Flash records.

This is a read-only second opinion on audit_campaign.py. It uses the standard
library, no emulator, no private strategies and no progress code from the game.
The summary intentionally omits all seeds, parties, button sequences and moves.
"""
from argparse import ArgumentParser
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
from struct import pack, unpack_from
from zlib import crc32


ROOT = Path(__file__).resolve().parents[2]
ROUNDS = [8] * 10 + [4] * 8 + [5, 1]
SECTORS = [3884] + [3968] * 3 + [3848] + [3968] * 9
FIELDS = ('wins', 'losses', 'draws', 'forfeits', 'perfect', 'turns', 'retries', 'attempts')


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def digest(data):
    return sha256(data).hexdigest()


def bank(data, generation):
    require(len(data) in (131072, 131088), 'Flash length')
    first = 14 * (generation & 1)
    files = {}
    for sector in range(first, first + 14):
        offset = sector * 4096
        key, checksum, marker, count = unpack_from('<HHII', data, offset + 4084)
        require(key < 14 and key not in files, 'sector identity')
        require(marker == 0x08012025 and count == generation, 'bank generation')
        raw = data[offset:offset+SECTORS[key]]
        n = sum(unpack_from('<%dI' % (len(raw) // 4), raw)) & 0xffffffff
        require(checksum == (n + (n >> 16)) & 65535, 'native checksum')
        files[key] = raw
    ext = files[13][2000:]
    crc, tag, gen, version, revision = unpack_from('<I4sIBH', ext)
    require(tag == b'ABT2' and gen == generation and version == 2 and revision == 1, 'schema')
    require(crc32(ext[4:]) == crc and not ext[32], 'archive CRC or active suspension')
    return ext


def manifest(path):
    raw = (path / 'journey.json').read_bytes()
    require(digest(raw) == (path / 'journey.sha256').read_text().strip(), 'manifest digest')
    return json.loads(raw)


def inspect_stage(report, stage, observed, *, complete=True):
    route, number = divmod(stage, 20)
    rounds = ROUNDS[number]
    first = 1 + route*80 + number*8 if number < 10 else 161 + route*38 + sum(ROUNDS[10:number])
    require(report['route'] == route and report['stage'] == stage, 'calendar')
    matches, tries = report['matches'], report['attempts']
    require(tries and matches, 'empty series')
    totals, best, i = Counter(), 0, 0
    roster = report['team']
    require(len(roster) == len({species for species, _ in roster}) == 6, 'roster')
    locked = matches[0]['locked']
    require(len(locked) == len({slot[0] for slot in locked}) == 6, 'six distinct members')
    require(all((item != 'NONE') == bool(slot[1]) for (_, item), slot in zip(roster, locked)),
            'equipped slots')
    held = [item for _, item in locked if item]
    require(len(held) == len(set(held)), 'items')
    for idx, attempt in enumerate(tries):
        require(attempt['index'] == i < len(matches) and matches[i]['attempt'] == idx,
                'attempt boundary')
        start, end = attempt['start'], attempt['end']
        previous = tries[idx-1]['end'] if idx else (-1, -1)
        require(previous[0] < start[0] < end[0] <= len(report['pad']) and
                previous[1] < start[1] < end[1] <= report['frames'], 'attempt timeline')
        totals['attempts'] += 1
        credits = perfect = wins = turns = 0
        while i < len(matches) and matches[i]['attempt'] == idx:
            m = matches[i]
            require(m['locked'] == locked and m['wonBefore'] == wins, 'lineup or round')
            require(start[0] < m['at'] < m['end'] < end[0] and
                    start[1] < m['frame'] < m['endFrame'] < end[1] and
                    (not i or (m['frame'] > matches[i-1]['endFrame'] and m['at'] > matches[i-1]['end'])),
                    'battle timeline')
            require(m['mode'] == int(number >= 10) and 0 <= m['skill'] <= 5, 'battle mode')
            require(m['creditsBefore'] == credits and m['rival'] == first+wins, 'credit or opponent')
            for key in ('order', 'opponentOrder'):
                require(len(m[key]) == len(set(m[key])) == 3 and
                        all(0 <= j < 6 for j in m[key]), key)
            observed.add(m['rival'])
            outcome = m['outcome']
            require(outcome in (1, 2, 3), 'non-standard outcome')
            require(m['turns'] > 0 and 0 <= m['fainted'] <= 3, 'turns or faint count')
            require(m['won'] == wins + int(outcome == 1), 'win count')
            bonus = outcome == 1 and not m['fainted'] and number < 10
            # Retry payment occurs after acknowledging this result.
            require(m['credits'] == credits + int(bonus), 'result credits')
            totals[FIELDS[outcome - 1]] += 1
            totals['turns'] += m['turns']
            turns += m['turns']
            i += 1
            if outcome == 1:
                wins += 1
                if not m['fainted']:
                    perfect += 1
                    totals['perfect'] += 1
                    credits += int(bonus)
            elif outcome == 2:
                if not credits:
                    break
                credits -= 1
                totals['retries'] += 1
            if wins == rounds:
                break
        require(wins == attempt['wins'], 'attempt wins')
        won = wins == rounds
        require(won == (complete and idx+1 == len(tries)), 'unexpected title status')
        require(attempt['status'] == ('won' if won else 'lost'), 'ending')
        best = max(best, perfect)
    require(i == len(matches), 'unconsumed battles')
    if not complete:
        return None, totals
    record = pack('<HHHBB', len(tries), 1, turns, rounds, best)
    return record, totals


def trials(root, count, rom, runner):
    # These registrations were never saved into the final history. Reconcile
    # their inputs to the same prior checkpoint without adding a trophy.
    events = {}
    for path in sorted(root.glob('trial-*/run/journey.json')):
        item = manifest(path.parent)
        stage = item['stage']
        if stage >= count:
            continue
        require(0 <= stage < 40 and item['native'], 'trial identity')
        require(item['rom'] == rom and item['runner'] == runner, 'trial build')
        prev = (root / f'{stage-1:02d}' / 'award.sav').read_bytes() if stage else b''
        require(item['previous'] == digest(prev), 'trial predecessor')
        fail = 'error' in item
        if not fail:
            inspect_stage(item, stage, set(), complete=False)
        # Preserve resolved attempts of an interrupted run, but do not
        # classify an unfinished battle as a defeat.
        stats = events.setdefault(stage, Counter())
        stats['batches'] += 1
        stats['errors'] += int(fail)
        stats['finishedAttempts'] += sum(a['status'] in ('lost', 'won') for a in item['attempts'])
        stats['finishedBattles'] += sum('outcome' in m for m in item['matches'])
        stats['turns'] += sum(m['turns'] for m in item['matches'] if 'outcome' in m)
    keys = ('batches', 'errors', 'finishedAttempts', 'finishedBattles', 'turns')
    total = {k:sum(row[k] for row in events.values()) for k in keys}
    total['events'] = [dict(stage=n, **events[n]) for n in sorted(events)]
    return total


def check(root, count, coast):
    rom = digest((root / 'build/emerald_battle_tower.gba').read_bytes())
    runner = digest((root / 'build/runner').read_bytes())
    observed, stats, records = set(), [Counter(), Counter()], bytearray(320)
    previous = b''
    entries = []
    min_heap = min_sp = None
    equipped = 0
    for stage in range(count):
        path = root / f'{stage:02d}'
        report = manifest(path)
        audit = json.loads((root / 'audit' / f'{stage:02d}.json').read_text())
        require(report['native'] and report['previous'] == digest(previous), 'profile chain')
        require(rom == report['rom'] and runner == report['runner'], 'build')
        current = (path / 'award.sav').read_bytes()
        require(len(current) in (131072, 131088) and digest(current) == report['after'], 'Flash digest')
        ext = bank(current, stage+1)
        if previous:
            bank(current, stage)
            first = (stage & 1) * 14 * 4096
            last = first + 14 * 4096
            require(current[first:last] == previous[first:last], 'prior save replaced')
        route = stage // 20
        require(ext[16] == route and ext[18] == coast, 'active route or coast revision')
        record, row = inspect_stage(report, stage, observed)
        equipped += sum(item != 'NONE' for _, item in report['team'])
        min_sp = min(min_sp or report['minSp'], report['minSp'])
        free = min(min(m['heap'], m['resultHeap']) for m in report['matches'])
        min_heap = min(min_heap or free, free)
        records[8*stage:8*stage+8] = record
        stats[route].update(row)
        stats_bytes = pack('<16I', *(r[field] for r in stats for field in FIELDS))
        require(ext[96:480] == stats_bytes+records == bytes.fromhex(report['history']),
                f'statistics or title record at stage {stage}')
        require(audit == dict(rom=rom, sha=digest(current), rounds=ROUNDS[stage % 20],
                              stage=stage, frames=report['frames'], turns=row['turns'],
                              matches=len(report['matches']), attempts=row['attempts']), 'replay record')
        entries.append({key: audit[key] for key in ('stage', 'rounds', 'attempts', 'matches', 'turns', 'frames')})
        previous = current
    require(len(observed) == sum(row['rounds'] for row in entries), 'repeated opponents')
    if count == 40:
        require(observed == set(range(1, 237)), 'incomplete campaign')
    return dict(rom=rom, runner=runner, stages=count, opponents=len(observed),
                minHeapAtMenus=min_heap, minStackPointer=min_sp, equippedSlots=equipped,
                totals={k:sum(row[k] for row in entries) for k in entries[0] if k != 'stage'},
                routes=[{k:stats[n][k] for k in FIELDS} for n in range(2)], stagesChecked=entries,
                outsideChain=trials(root, count, rom, runner))


if __name__ == '__main__':
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('campaign', type=Path)
    parser.add_argument('--prefix', type=int, default=40, choices=range(1, 41))
    parser.add_argument('--previous-coast', action='store_true')
    args = parser.parse_args()
    root = args.campaign.resolve()
    require(ROOT / '.local' in root.parents, 'expected a private campaign folder')
    print(json.dumps(check(root, args.prefix, int(not args.previous_coast)), indent=2))
