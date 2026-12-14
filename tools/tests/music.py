"""Play the stadium and tower themes from real campaign checkpoints in mGBA.

The private button logs are read in place. The report contains only audio data.
Each audio sample gets its own isolated core and a copy of the prior award.
"""
from argparse import ArgumentParser
from contextlib import closing
from pathlib import Path
import json
import re
import subprocess
import tempfile

from battle import Journey, ROOT, ROM, SYMS, check, desk, session
from coast import DOCK, NEW, walk
from qualify import digest, manifest


# The first four entries cover the four cups. The others cover all floors,
# the League, the pavilion and their special last-round themes.
SCHEDULE = (
    (0, 0, 'B_DOME', 'VS_TRAINER'), (1, 0, 'B_PALACE', 'VS_RIVAL'),
    (2, 0, 'B_FACTORY', 'VS_GYM_LEADER'), (6, 0, 'B_PYRAMID_TOP', 'VS_FRONTIER_BRAIN'),
    (10, 0, 'OCEANIC_MUSEUM', 'VS_AQUA_MAGMA'), (11, 0, 'B_PALACE', 'VS_RIVAL'),
    (12, 0, 'VICTORY_ROAD', 'VS_REGI'), (13, 0, 'B_FACTORY', 'RG_VS_GYM_LEADER'),
    (14, 0, 'B_PYRAMID', 'VS_AQUA_MAGMA_LEADER'), (15, 0, 'MT_PYRE', 'VS_MEW'),
    (16, 0, 'MT_PYRE_EXTERIOR', 'RG_VS_LEGEND'), (17, 0, 'B_PIKE', 'RG_VS_MEWTWO'),
    (18, 0, 'ENCOUNTER_CHAMPION', 'VS_ELITE_FOUR'), (19, 0, 'CAVE_OF_ORIGIN', 'RG_VS_DEOXYS'),
    (10, 3, 'OCEANIC_MUSEUM', 'VS_CHAMPION'), (18, 4, 'ENCOUNTER_CHAMPION', 'RG_VS_CHAMPION'),
    (39, 0, 'CAVE_OF_ORIGIN', 'RG_VS_DEOXYS'),
)
HEADER = (ROOT / 'pokeemerald/include/constants/songs.h').read_text()
SONGS = {name: int(num) for name, num in re.findall(r'#define MUS_(\w+)\s+(\d+)', HEADER)}
SYMBOLS = subprocess.check_output(['arm-none-eabi-nm', ROM.with_suffix('.elf')], text=True)
TABLE = int(re.search(r'^([\da-f]+) \w gSongTable$', SYMBOLS, re.M)[1], 16)
PLAYER = SYMS['gMPlayInfo_BGM'][0]


def measure(game, track):
    game.inputs('90')
    pointer = game.read(TABLE + SONGS[track] * 8)
    check(pointer and game.read(PLAYER) == pointer, ('wrong theme', track, hex(game.read(PLAYER))))
    before = game.read(PLAYER + 12)
    game.reply('a')
    game.inputs('192')
    _, rate, samples, changes, peak, clipped = game.reply('a')
    clock = game.read(PLAYER + 12) - before
    check(clock > 0 and game.read(PLAYER) == pointer, ('interrupted', track))
    check(int(rate) == 65536 and int(samples) == 210672, ('sampling', track, rate, samples))
    check(int(changes) > 1000 and int(peak) > 0, ('silence', track))
    return dict(track=track, rate=int(rate), clock=clock, samples=int(samples),
                changes=int(changes), peak=int(peak), clipped=int(clipped))


def previous_save(root, stage, path):
    data = manifest(root / f'{stage:02d}')
    source = (root / f'{stage-1:02d}/award.sav').read_bytes() if stage else b''
    check(data['native'] and data['previous'] == digest(source), 'campaign source')
    check(data['rom'] == digest(ROM.read_bytes()), 'campaign build')
    if source:
        (path / 'fixture.sav').write_bytes(source)
    return data


def play(root, output, stage, won, intro, fight):
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        path = Path(tmp)
        data = previous_save(root, stage, path)
        entry = next(row for row in data['matches'] if row['wonBefore'] == won)
        with closing(Journey(path, output)) as game:
            game.inputs(' '.join(data['pad'][:entry['at']]))
            check(desk(game)['scene'] == 14 and session(game)['rival'] == entry['rival'], 'VS')
            check(game.read('gRngValue') == entry['seed'], 'different prefix')
            # Only extend time after reaching the recorded VS. This is an
            # audio test and is never counted as a win or a campaign replay.
            before = measure(game, intro)
            game.begin()
            game.wait()
            after = measure(game, fight)
            return [before, after]


def ceremony(root, output):
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        path = Path(tmp)
        data = previous_save(root, 19, path)
        final = data['matches'][-1]
        with closing(Journey(path, output)) as game:
            game.inputs(' '.join(data['pad'][:final['end']]))
            check(desk(game)['scene'] == 15 and session(game)['outcome'] == 1, 'result')
            victory = measure(game, 'VICTORY_TRAINER')
            game.inputs('a 24')
            check(desk(game)['scene'] == 17, 'trophy')
            award = measure(game, 'HALL_OF_FAME')
            game.inputs('a 26')
            check(desk(game)['scene'] == 33, 'ending')
            return [victory, award, measure(game, 'CREDITS')]


def defeat(root, output):
    for stage in range(40):
        matches = manifest(root / f'{stage:02d}')['matches']
        loss = next((m for m in matches if m['outcome'] == 2), None)
        if loss:
            break
    else:
        return []
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        path = Path(tmp)
        data = previous_save(root, stage, path)
        with closing(Journey(path, output)) as game:
            game.inputs(' '.join(data['pad'][:loss['end']]))
            check(desk(game)['scene'] == 15 and session(game)['outcome'] == 2, 'defeat')
            return [measure(game, 'B_TOWER_RS')]


def shore(root, output, night):
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        path = Path(tmp)
        if night:
            last = root / '39'
            data = manifest(last)
            save = (last / 'award.sav').read_bytes()
            check(data['native'] and data['after'] == digest(save) and
                  data['rom'] == digest(ROM.read_bytes()), 'night profile')
            (path / 'fixture.sav').write_bytes(save)
        with closing(Journey(path, output)) as game:
            game.inputs('205')
            title = measure(game, 'B_PALACE' if night else 'B_TOWER')
            game.inputs('s a 260 d64 150' if night else NEW.split(' ', 1)[1])
            walk(game, {DOCK})
            theme = 'SOOTOPOLIS' if night else 'B_FRONTIER'
            main = measure(game, theme)
            walk(game, {(21, 40)})
            concert = measure(game, 'SLATEPORT')
            walk(game, {DOCK})
            return [title, main, concert, measure(game, theme)]


def run():
    parser = ArgumentParser()
    parser.add_argument('campaign', type=Path)
    args = parser.parse_args()
    root = args.campaign.resolve()
    check(ROOT / '.local' in root.parents, 'expected a private campaign folder')
    output = Path(tempfile.mkdtemp(prefix='music-', dir=ROOT / '.local'))
    print(output, flush=True)
    samples = []
    for stage, won, intro, fight in SCHEDULE:
        rows = play(root, output, stage, won, intro, fight)
        samples.extend(rows)
        print('OK', stage, won+1, intro, fight, flush=True)
    samples.extend(ceremony(root, output))
    samples.extend(defeat(root, output))
    for night in (False, True):
        samples.extend(shore(root, output, night))
        print('OK shore', 'Moon' if night else 'Sun', flush=True)
    report = dict(rom=digest(ROM.read_bytes()), samples=samples)
    (output / 'audio.json').write_text(json.dumps(report, indent=2))
    check(not any(row['clipped'] for row in samples), 'audio sample at full scale')
    print('PASS', len(samples), 'audio windows,', len(set(r['track'] for r in samples)), 'themes')


if __name__ == '__main__':
    run()
