"""Replay the vanilla reference with button input and a fresh Flash file."""
from hashlib import sha1
from pathlib import Path
import json
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ROM = ROOT / "pokeemerald/pokeemerald.gba"
RUNNER = ROOT / ".local/runner"
KEYS = {"a": 1, "b": 2, "s": 8, "r": 16, "l": 32, "u": 64, "d": 128, "": 0}
# Bare number: idle frames. Bare button: 2 down, 10 up.
# a14x3: three 14-frame presses separated by 10 released frames.
NEW_GAME = {
    "title": "180 a 150 s 120 225 145",
    "menu": "s 160",
    "profile": "a 110 a14x40 a14x31 a14x9 115 a 140 a 110 r r r r a 15 l l l a 15 l u a 15 s 15 a 120",
    "field": "a14x25 590 a14x16 650 s 45 280 s 45",
    "saved": "d d a 100 a 125 a 245 125 60"
}
RESUME = {
    "continue": "180 a 150 s 490 s 160",
    "loaded": "a 230",
    "starter": "r70 130 a15x40 a16x21 35 u92 110 l30 9 u a 85 a 120 a 130 a 85 u a 100 a14x27 60 r30 12 u25 140 a14x45 32 r32 8 d90 115 r32 8 d40 120 r144 14 u32 105 a14x32 32 a14x16 22 u112 105 b14x14 28 u120 100 r48 10 d32 12 r a 95 a14x40 30 b14x9 110 u32 10 l48 8 u30 108 d125 120 l48 10 u170 60 b14x18 40 u104 110 b14x30 40 l64 12 u a 155",
    "battle": "a 60 a 490 a 230",
    "moves": "a 28",
    "turn": "a 440",
    "won": "a14x44 40",
    "returned": "a14x16 45"
}


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def commands(sequence):
    for token in sequence.split():
        key, duration, repeat = re.fullmatch(r"([absrlud]?)(\d*)(?:x(\d+))?", token).groups()
        for _ in range(int(repeat or 1)):
            yield f"f {KEYS[key]} {duration or 2}"
            if repeat or not duration:
                yield "f 0 10"


def replay(route, work, dest, symbols, results):
    requests = {
        "callback": ("r", symbols["gMain"][0] + 4),
        "status": ("b", symbols["gSaveFileStatus"][0]),
        "counter": ("r", symbols["gSaveCounter"][0]),
        "outcome": ("b", symbols["gBattleOutcome"][0]),
        "flags": ("r", symbols["gBattleTypeFlags"][0]),
        "party": ("b", symbols["gPlayerPartyCount"][0]),
    }
    script = []
    controller = symbols["gBattlerControllerFuncs"][0]
    move_input = symbols["HandleInputChooseMove"][0] & ~1
    observed_frames = 0
    for name, keys in route.items():
        for command in commands(keys):
            if name != "moves":
                script.append(command)
                continue
            # Sample every emulated frame from the first press on FIGHT.
            _, mask, frames = command.split()
            for _ in range(int(frames)):
                script.extend([f"f {mask} 1", f"r {controller:x}"])
                observed_frames += 1
        script.extend(f"{op} {addr:x}" for op, addr in requests.values())
        if name in ("loaded", "battle", "moves", "returned"):
            script.append("h %x %x" % symbols["gHeap"])
        script.append("s")
    process = subprocess.run([RUNNER, ROM], input="\n".join(script + ["q", ""]),
                             cwd=work, text=True, stdout=subprocess.PIPE, timeout=120)
    require(process.returncode == 0, f"mGBA runner failed {process.returncode}: {process.stdout[-600:]}")
    lines = iter(process.stdout.splitlines())
    for index, name in enumerate(route):
        row = {}
        if name == "moves":
            for frame in range(1, observed_frames + 1):
                kind, addr, value = next(lines).split()
                require(kind == "memory" and int(addr, 16) == controller, "player controller")
                if int(value, 16) & ~1 == move_input:
                    row.setdefault("moveInputFrames", frame)
            require("moveInputFrames" in row, "move input handler never activated")
        for label, (_, address) in requests.items():
            kind, addr, value = next(lines).split()
            require(kind == "memory" and int(addr, 16) == address, label)
            row[label] = int(value, 16)
        kind, first, second = next(lines).split()
        if kind == "heap":
            row.update(heapFree=int(first), largestFree=int(second))
            kind, first, second = next(lines).split()
        require(kind == "frame", name)
        row.update(frame=int(first), minSp=int(second, 16))
        results[name] = row
        print(name, row, flush=True)
        for factor in (1, 4):
            path = dest / (name + ("" if factor == 1 else "-4x") + ".png")
            subprocess.run(["ffmpeg", "-v", "error", "-n", "-i", work / f"{index}.ppm",
                            "-vf", f"scale={240*factor}:{160*factor}:flags=neighbor",
                            "-frames:v", "1", path], check=True)


def main():
    digest = sha1(ROM.read_bytes()).hexdigest()
    require(digest == "f3ae088181bf583e55daf962a92bb46f4f1d07b7", "Only the reference ROM is supported")
    entries = subprocess.check_output(["arm-none-eabi-nm", "-S", ROM.with_suffix(".elf")], text=True)
    symbols = {parts[3]: (int(parts[0], 16), int(parts[1], 16))
               for line in entries.splitlines() if len(parts := line.split()) == 4}
    dest = Path(tempfile.mkdtemp(prefix="reference-", dir=ROOT / ".local"))
    print(dest, flush=True)
    results = {}
    with tempfile.TemporaryDirectory(dir=dest) as folder:
        work = Path(folder)
        replay(NEW_GAME, work, dest, symbols, results)
        size = (work / "fixture.sav").stat().st_size
        require(size in (131072, 131088), f"Unexpected Flash length {size}")
        replay(RESUME, work, dest, symbols, results)
    (dest / "report.json").write_text(json.dumps(
        {"sha1": digest, "saveBytes": size, "samples": results}, indent=2) + "\n")
    require(results["menu"]["status"] == 0 and results["saved"]["counter"] == 1, "new save")
    require(results["continue"]["status"] == 1 and results["loaded"]["counter"] == 1, "save reload")
    for name in ("field", "loaded", "returned"):
        require(results[name]["callback"] & ~1 == symbols["CB2_Overworld"][0], name)
    for name in ("battle", "moves"):
        row = results[name]
        require(row["callback"] & ~1 == symbols["BattleMainCB2"][0]
                and row["flags"] == 0x14 and row["party"] == 1, name)
    require(results["returned"]["outcome"] == 1, "first battle victory")
    print("PASS: cold boot, native save, reload, first battle, victory and return")


if __name__ == "__main__":
    main()
