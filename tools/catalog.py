"""Build the same checked, immutable rental records for the host and cartridge."""
import json
import re
import unicodedata
if __package__:
    from . import gen3 as g, generate, encounters
else:
    import gen3 as g
    import generate, encounters

PRICES = json.loads((g.ROOT / 'data/eligibility.json').read_text())
CUPS = json.loads((g.ROOT / 'data/cups.json').read_text(), object_pairs_hook=generate.unique_fields)
PROFILES = {
    # HP, Atk, Def, Spe, SpA, SpD
    "runner": ("JOLLY",   (12, 244, 0, 252, 0, 0)),
    "blade":  ("ADAMANT", (52, 252, 0, 204, 0, 0)),
    "guard":  ("ADAMANT", (220, 236, 36, 0, 0, 16)),
    "spark":  ("TIMID",   (12, 0, 0, 252, 244, 0)),
    "bloom":  ("MODEST",  (84, 0, 0, 172, 252, 0)),
    "tank":   ("MODEST",  (224, 0, 48, 0, 212, 24)),
    "mixed":  ("NAIVE",   (0, 144, 0, 212, 152, 0)),
    "brave":  ("BRAVE",   (196, 176, 0, 0, 136, 0)),
    "quiet":  ("QUIET",   (196, 100, 0, 0, 212, 0)),
    "wall":   ("BOLD",    (228, 0, 208, 0, 72, 0)),
    "ward":   ("CALM",    (232, 0, 24, 0, 52, 200)),
    "armor":  ("IMPISH",  (228, 68, 212, 0, 0, 0)),
    "anchor": ("CAREFUL", (236, 76, 0, 0, 0, 196)),
    "relay":  ("TIMID",   (228, 0, 20, 248, 0, 12)),
    "swift":  ("JOLLY",   (228, 20, 12, 248, 0, 0)),
    "even":   ("SERIOUS", (128, 80, 60, 100, 80, 60)),
}


def approved(key, cup):
    p = PRICES[cup["key"]]
    h, w = g.size(key)
    return (sum(g.stats(key)) <= p.get("maxBaseTotal", 999)
            and h <= p.get("maxHeightDm", 999) and w <= p.get("maxWeightHg", 9999)
            and (not p.get("baseEvolvingOnly") or key not in g.parent and key in g.evolution)
            and key not in PRICES.get(p.get("exclude"), "").split())


def kits():
    result = {}
    for line in g.rows("rentals.txt"):
        key, costs, role, slot, *moves = line.split()
        assert key in g.dex and key not in result, key
        assert re.fullmatch(r"[0-5]{3}", costs) and role in PROFILES, line
        assert slot in ("0", "1") and g.talents(key)[int(slot)] != "NONE", line
        available = g.learnset(key)
        if key == "SMEARGLE":  # Sketch copies permanent moves under Gen III rules
            available = set(g.moves) - {"NONE", "STRUGGLE", "SKETCH", "CHATTER"}
        assert len(set(moves)) == len(moves) == min(4, len(available)), line
        assert set(moves) <= available, (key, set(moves) - available)
        result[key] = (costs, role, int(slot), moves)
    return result


def rental(key, cup, kit):
    costs, role, slot, moves = kit
    number = g.dex.index(key) + 1
    rule = cup["id"]
    set_id = number + 386 * (rule - 1)
    level = cup["min"] + int((costs + '0')[rule-1])
    nature, ev = PROFILES[role]
    # Deterministic personalities. The price and rule never change a rental's gender or form.
    pid = 25 * (158723 + number * 18743) + g.nature[nature]
    # Choose useful Hidden Power typings (Ice on Electric, Grass on Water).
    iv = [31] * 6
    if "HIDDEN_POWER" in moves:
        iv = [31, 30, 30, 31, 31, 31] if "ELECTRIC" in g.type_pair(key) else [31, 30, 31, 31, 30, 31]
    if "HIDDEN_POWER" not in moves and role in {"ward", "wall", "spark", "relay", "bloom", "tank"}:
        iv[1] = 18
    assert cup['min'] <= level <= cup['max'] and sum(ev) <= 510 and max(ev) <= 255 and min(ev) >= 0, key
    assert max(iv) <= 31 and min(iv) >= 0 and pid < 2**32 and pid % 25 == g.nature[nature]
    assert (pid >> 16) ^ (pid & 65535) ^ 0x4542 ^ 0x5401 >= 8, key
    return dict(id=set_id, species=g.species[key], moves=[g.moves[m] for m in moves] + [0]*(4-len(moves)),
                pid=pid, rule=rule, level=level, nature=g.nature[nature], ability=slot, iv=iv, ev=ev)


def gear():
    result = {}
    for line in g.rows("equipment.txt"):
        key, cat, allowed, fr, en, desc_fr, desc_en = line.split("|")
        holders = [] if allowed == '-' else [g.species[k] for k in allowed.split()]
        assert key in g.items and key not in result and len(holders) <= 2, key
        assert key == "NONE" or "holdEffect =" in g.item_info[key], key
        assert 0 <= int(cat) <= 6 and max(len(fr), len(en)) <= 13, key
        result[key] = (g.items[key], holders + [0]*(2-len(holders)), int(cat), fr, en, desc_fr, desc_en)
    assert result['NONE'][0] == 0
    return result


def c_array(values):
    return "{" + ",".join(c_array(x) if isinstance(x, (tuple, list)) else str(x) for x in values) + "}"


def quote(text):
    return '_("' + text.replace("'", "’") + '")'


def table(name, size, rows, columns=2):
    out = [f"static const u8 {name}[][{columns}][{size}] = {{"]
    for i, *words in rows:
        assert len(words) == columns and max(map(len, words)) < size, words
        out.append(f"    [{i}] = " + c_array([quote(s) for s in words]) + ",")
    return "\n".join(out + ["};"])


def names():
    fr = [s.replace("_", " ") for s in " ".join(g.rows("species-fr.txt")).split()]
    en = [g.names[k].title().replace("Farfetch'D", "Farfetch'd") for k in g.dex]
    assert len(fr) == len(set(fr)) == len(en) == 386
    return [(g.species[k], a, b) for k, a, b in zip(g.dex, fr, en)]


def alpha(value):
    return unicodedata.normalize("NFD", value.casefold()).encode("ascii", "ignore")


def effectiveness():
    body = g.read('src/battle_main.c').split('const u8 gTypeEffectiveness[',1)[1].split('};',1)[0]
    table = [[4]*18 for _ in range(18)]
    entries = re.findall(r'TYPE_(\w+),\s*TYPE_(\w+),\s*TYPE_MUL_(\w+)',body)
    assert len(entries) == 112
    for a,b,v in entries:
        if a not in ('ENDTABLE','FORESIGHT'):
            table[g.types[a]][g.types[b]] = {'SUPER_EFFECTIVE':8,'NOT_EFFECTIVE':2,'NO_EFFECT':0}[v]
    g.write('chart.h', 'static const uint8_t sChart[18][18] = ' + c_array(table) + ';')


def palette_rows():
    # Packed 4bpp tile rows and their transparent-pixel mask. The source
    # glyphs remain the original game's 2-bit Latin font at run time.
    rows = []
    for ink in range(16):
        fg = [0, ink, 8 if ink == 1 else 1, 0]
        def tile(b):
            pixels = [fg[(b >> (6-2*i)) & 3] for i in range(4)]
            return sum((p | (0xf0000 if p else 0)) << (4*i) for i, p in enumerate(pixels))
        rows.append(["0x%08x" % tile(b) for b in range(256)])
    g.write("tile_ink.h", "static const u32 sInk[16][256] = " + c_array(rows) + ";")


def lexicon(kits):
    text = [r.split("|") for r in g.rows("strings.txt")]
    assert len(set(t[0] for t in text)) == len(text)
    strings = ["enum EbtTextId {"] + ["    ET_" + t[0] + "," for t in text]
    strings.append("    ET_STRING_COUNT\n};")
    g.write("strings.h", "\n".join(strings))
    labels = [table("sText", 54, [("ET_" + t[0], *t[1:]) for t in text])]
    for name, file, keys, used in [
            ("Move", "moves.txt", g.moves, set(g.moves) - {"NONE"}),
            ("Ability", "abilities.txt", g.ability, set(g.ability))]:
        rows = [r.split("|") for r in g.rows(file)]
        named = set(r[0] for r in rows)
        assert used == named, used ^ named
        assert all(len(r[1]) and len(r[2]) and len(r[3]) and len(r[4]) for r in rows), file
        assert len(named) == len(rows) and all(len(r) == 5 for r in rows)
        labels.append(table("s"+name+"Names", 13, [(keys[k], a, b) for k,a,b,_,_ in rows]))
        labels.append(table("s"+name+"Tips", 49, [(keys[k], a, b) for k,_,_,a,b in rows]))
    fr = "Normal Combat Vol Poison Sol Roche Insecte Spectre Acier ??? Feu Eau Plante Électrik Psy Glace Dragon Ténèbres".split()
    en = "Normal Fighting Flying Poison Ground Rock Bug Ghost Steel ??? Fire Water Grass Electric Psychic Ice Dragon Dark".split()
    labels.append(table("sTypes", 10, [(i,a,b) for i,(a,b) in enumerate(zip(fr,en))]))
    fr = "Hardi Solo Brave Rigide Mauvais Assuré Docile Relax Malin Lâche Timide Pressé Sérieux Jovial Naïf Modeste Doux Discret Pudique Foufou Calme Gentil Malpoli Prudent Bizarre".split()
    labels.append(table("sNatures", 10, [(i,fr[i],k.title()) for k,i in g.nature.items()]))
    g.write("lexicon.h", "\n".join(labels))


def build():
    config = kits()
    assert set(config) == set(g.dex), set(g.dex) - set(config)
    effectiveness()
    palette_rows()
    lexicon(config)
    items = gear()
    import sys
    encounters.build(sys.modules[__name__], config, items)
    sets = []
    counts = []
    definitions = generate.generate(CUPS)
    out = [definitions, "const struct EbtSet ebtSets[EBT_SET_MAX + 1] = {"]
    for cup in sorted(CUPS["rules"], key=lambda x: x["id"]):
        group = [rental(k, cup, config[k]) for k in g.dex if k in config and approved(k, cup)]
        counts.append(len(group))
        sets.extend(group)
    for s in sets:
        out.append(f"    [{s['id']}] = " + c_array(s.values()) + ",")
    out.extend(["};", "const struct EbtEquipment ebtGear[] = {"])
    for item in items.values():
        out.append("    " + c_array(item[:3]) + ",")
    out.extend(["};", f"const uint16_t ebtGearCount = {len(items)};"])
    g.write("definitions.h", "\n".join(out))
    labels = names()
    indexes = [list(range(1, 387))]
    indexes += [sorted(indexes[0], key=lambda i: alpha(labels[i-1][lang])) for lang in (1, 2)]
    g.write("catalog.h", "\n".join([
        "const u16 gEbtIndex[3][EBT_DEX] = " + c_array(indexes) + ";",
        "const u16 gEbtSpecies[EBT_DEX+1] = " + c_array([0]+[g.species[k] for k in g.dex]) + ";",
        table("sSpecies", 11, labels),
        table("sItems", 14, [(v[0], *v[3:5]) for v in items.values()]),
        table("sItemTips", 46, [(v[0], *v[5:7]) for v in items.values()]),
        table("sRules", 24, [(r["id"], r["fr"], r["en"]) for r in CUPS["rules"]]),
    ]))
    print(f"EBT | {len(config)} kits | {counts} rentals | {len(items)-1} items")
    return sets


if __name__ == "__main__":
    build()
