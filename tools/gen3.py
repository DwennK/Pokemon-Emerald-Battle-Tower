"""Read the supplied Gen III source tables. No data downloads or ROM extraction."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "game"
SOURCE = GAME / "data/ebt/source"
OUT = GAME / "src/data/ebt"


def read(path):
    return (GAME / path).read_text(encoding="utf-8")


def data(path):
    return read(f"src/data/{path}.h")


def ids(table, prefix):
    return {k: int(v) for k, v in re.findall(
        rf"^#define {prefix}_(\w+)\s+(\d+)\b", read(f"include/constants/{table}.h"), re.M)}


def blocks(src, prefix="SPECIES"):
    entries = re.split(rf"^\s*\[{prefix}_(\w+)\]\s*=\s*", src, flags=re.M)
    return dict(zip(entries[1::2], entries[2::2]))


def field(src, name, default=None):
    value = re.search(rf"\.{name}\s*=\s*([^,\n]+)", src)
    if value:
        return value[1].strip()
    if default is not None:
        return default
    raise ValueError(f"no field {name}: {src[:100]}")


def write(name, body):
    path = OUT / name
    path.parent.mkdir(parents=True, exist_ok=True)
    s = "// Generated from project data. Edit the sources under game/data/ebt/source/ and tools/.\n" + body + "\n"
    if not path.exists() or path.read_text() != s:
        path.write_text(s)


dex = re.findall(r"^\s+NATIONAL_DEX_(\w+),", read("include/constants/pokedex.h"), re.M)[1:387]
species = ids("species", "SPECIES")
moves = ids("moves", "MOVE")
ability = ids("abilities", "ABILITY")
nature = ids("pokemon", "NATURE")
types = ids("pokemon", "TYPE")
items = {key: i for i, key in enumerate(re.findall(
    r"^    ITEM_(\w+),", read("include/constants/items.h").split("};")[0], re.M))}
info = blocks(data("pokemon/species_info"))
sizes = blocks(data("pokemon/pokedex_entries"), "NATIONAL_DEX")
move_info = blocks(data("battle_moves"), "MOVE")
item_info = blocks(data("items"), "ITEM")
evolution = {k: re.findall(r"SPECIES_(\w+)", v)
             for k, v in blocks(data("pokemon/evolution")).items() if "EVO_" in v}
parent = {kid: k for k, children in evolution.items() for kid in children}
level = dict(re.findall(r"(s\w+LevelUpLearnset)\[\] = \{(.*?)\};",
                        data("pokemon/level_up_learnsets"), re.S))
ptrs = dict(re.findall(r"\[SPECIES_(\w+)\]\s*=\s*(s\w+LevelUpLearnset)", data("pokemon/level_up_learnset_pointers")))
tm = blocks(data("pokemon/tmhm_learnsets"))
tutor = blocks(data("pokemon/tutor_learnsets"))
egg = dict(re.findall(r"egg_moves\((\w+),(.+?)\)", data("pokemon/egg_moves"), re.S))
names = dict(re.findall(r'\[SPECIES_(\w+)\]\s*=\s*_\("([^"]+)"\)', data("text/species_names")))
assert len(dex) == len(set(dex)) == 386 and dex[0] == "BULBASAUR" and dex[-1] == "DEOXYS"


def learnset(key):
    result = set()
    while key:
        result.update(re.findall(r"MOVE_(\w+)", level[ptrs[key]]))
        result.update(re.findall(r"\.(\w+)\s*=\s*TRUE", tm.get(key, "")))
        result.update(re.findall(r"MOVE_(\w+)", tutor.get(key, "")))
        result.update(re.findall(r"MOVE_(\w+)", egg.get(key, "")))
        key = parent.get(key)
    return result - {"NONE"}


def stats(key):
    return tuple(int(field(info[key], "base" + stat)) for stat in
                 ("HP", "Attack", "Defense", "Speed", "SpAttack", "SpDefense"))


def size(key):
    return tuple(int(field(sizes[key], dim)) for dim in ("height", "weight"))


def type_pair(key):
    return tuple(re.findall(r"TYPE_(\w+)", info[key])[:2])


def talents(key):
    return tuple(re.findall(r"ABILITY_(\w+)", info[key])[:2])


def rows(name):
    for line in (SOURCE / name).read_text().splitlines():
        content = line.partition("#")[0].strip()
        if content:
            yield content


if __name__ == "__main__":
    for i, key in enumerate(dex, 1):
        pool = learnset(key)
        assert pool and not pool - moves.keys(), (key, pool - moves.keys())
        assert len(talents(key)) == len(type_pair(key)) == 2, key
        print(i, key, "+".join(type_pair(key)), sum(stats(key)), *size(key), *talents(key), len(pool))
