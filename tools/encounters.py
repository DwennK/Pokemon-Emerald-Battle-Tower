"""Compile authored six-member rosters, never roll an opponent at runtime."""
import re
from itertools import combinations
if __package__:
    from . import gen3 as g
else:
    import gen3 as g

STYLES = "rush wall sun rain relay status pivot trick sand frost pressure burst".split()
CLASSES = set(re.findall(r"^#define FACILITY_CLASS_(\w+)\s+0x",g.read("include/constants/trainers.h"),re.M))


def read_rosters(c, kits, items):
    data = list(g.rows("encounters.txt"))
    assert len(data) % 4 == 0
    result = {}
    seen = set()
    for i in range(0,len(data),4):
        idx, rule, look, name, style, ai, arena, team = data[i].split('|')
        idx, rule, ai, arena = map(int,(idx, rule, ai, arena))
        assert idx not in result and 1 <= idx < 65535 and 1 <= rule <= 4, idx
        assert look in CLASSES and style in STYLES and 0 <= ai <= 5 and 0 <= arena <= 9, (look, style, ai, arena)
        assert 1 <= len(name) <= 7, name
        cup = c.CUPS["rules"][rule - 1]
        party, prices, species, gear = [], [], set(), set()
        for pair in team.split():
            key, _, item = pair.partition(":")
            item = item or "NONE"
            assert key not in species and key in kits and c.approved(key, cup), (idx, key)
            assert item in items and (not c.CUPS["defaults"]["uniqueItems"] or item not in gear), (idx,item)
            if item != "NONE":
                gear.add(item)
            species.add(key)
            s = c.rental(key,cup,kits[key])
            allowed = items[item][1]
            assert not allowed[0] or s["species"] in allowed, (idx,key,item)
            party.append((s["id"],g.items[item]))
            prices.append(s["level"])
        assert len(party) == 6 and len(species) == 6, idx
        legal = [t for t in combinations(range(6),3) if not cup["cap"] or sum(prices[i] for i in t) <= cup["cap"]]
        assert legal, (idx,prices)
        assert set().union(*legal) == set(range(6)), ('unusable opponent slot',idx,prices)
        identity = (rule, tuple(sorted(species)))
        assert identity not in seen, ("same roster twice",idx,identity)
        seen.add(identity)
        lines = [text.split("|") for text in data[i+1:i+4]]
        assert all(len(line)==2 and all(0 < len(s) <= 40 for s in line) for line in lines), (idx, lines)
        result[idx] = dict(rule=rule,look=look,name=name,style=style,ai=ai,arena=arena,party=party,lines=lines)
    return result


def validate_calendar(rows):
    """Check every playable slot in both campaigns against the actual ROM schedule."""
    stages = re.findall(r'\{\{\s*(\d+),\s*(\d+)\},\s*EBT_(CUP|CHAMPIONS),\s*EBT_(\w+),\s*(\d+),\s*(\d+)\}',
                        g.read("src/ebt/schedule.c"))
    assert len(stages) == 20
    visited, names, texts = set(), set(), set()
    for key,(day,moon,mode,category,division,rounds) in enumerate(stages):
        rule = 1 + ['LOW','SMALL','MIDDLE','SUPREME'].index(category)
        assert mode == ('CUP' if key<10 else 'CHAMPIONS')
        assert int(rounds) == ([8]*10 + [4]*8 + [5,1])[key]
        assert int(division) == (max(0,(key-2)%4) if 2 <= key < 10 else max(0,key-10))
        for rnd in range(int(rounds)):
            a,b = int(day)+rnd,int(moon)+rnd
            assert a != b and not visited.intersection((a,b)), (key,rnd,a,b)
            visited.update((a,b))
            left,right=rows[a],rows[b]
            assert left['name'] not in names and left['name']==right['name'], (a,b)
            names.add(left['name'])
            assert rule == left['rule'] == right['rule'] and left['look']==right['look'], (a,b)
            assert right['ai'] >= min(left['ai']+1, 5), (a,b)
            assert not ({s for s,i in left['party']} & {s for s,i in right['party']}), (a,b)
            for record in (left,right):
                for pair in record['lines']:
                    assert tuple(pair) not in texts, (a,b)
                    texts.add(tuple(pair))
    assert set(rows) == visited == set(range(1,237))


def build(c, kits, items):
    rows = read_rosters(c, kits, items)
    validate_calendar(rows)
    out = ["static const struct EbtRival sRivals[] = {"]
    for idx, row in sorted(rows.items()):
        text = [[c.quote(x) for x in line] for line in row['lines']]
        out.append(f"    [{idx}] = " + c.c_array([idx, row['rule'], 'FACILITY_CLASS_'+row['look'],
            STYLES.index(row['style']), row['ai'], row['arena'], c.quote(row['name']),
            [row['party']], *text]) + ",")
    out.append("};")
    g.write('encounters.h','\n'.join(out))
    print("EBT |",len(rows),"authored encounters")
    return rows
