"""Run phase 2 via mGBA buttons with isolated, disposable save files."""
from pathlib import Path
import os
import json
import re
import struct
import subprocess
import tempfile
from hashlib import sha256
from contextlib import ExitStack
from routes import WEST, RECEPTION, SELECTION, STADIUM_DOOR, GARDEN, FANG, BRIDGE, STAIRS

ROOT = Path(__file__).resolve().parents[1]
ROM = Path(os.environ.get("EBT_QUALIFIED_ROM", ROOT / "dist/emerald_battle_tower.gba")).resolve()
ELF = ROM.with_suffix(".elf") if "EBT_QUALIFIED_ROM" in os.environ else ROOT / "game/build/emerald_battle_tower.elf"
KEYS = dict(a=1, b=2, t=4, s=8, r=16, l=32, u=64, d=128, x=512, y=256)
SYMS = {v[3]: (int(v[0], 16), int(v[1], 16)) for line in
        subprocess.check_output(["arm-none-eabi-nm", "-S", "-nr", ELF], text=True).splitlines()
        if len(v := line.split()) == 4}


class Game:
    runner = Path(os.environ.get("EBT_QUALIFIED_RUNNER", ROOT / ".local/runner")).resolve()

    def __init__(self, path, output):
        self.path, self.output = path, output
        self.proc = subprocess.Popen([self.runner, ROM], cwd=path, text=True,
                                     stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        self.index = 0

    def send(self, line):
        self.proc.stdin.write(line + "\n")
        self.proc.stdin.flush()

    def reply(self, line):
        self.send(line)
        data = self.proc.stdout.readline().split()
        if not data:
            raise RuntimeError(f"mGBA exited at {line} ({self.proc.poll()})")
        return data

    def read(self, addr, byte=False):
        if isinstance(addr, str):
            addr = SYMS[addr][0]
        return int(self.reply(f"{'b' if byte else 'r'} {addr:x}")[2], 16)

    def block(self, addr, length=None):
        if isinstance(addr, str):
            addr, size = SYMS[addr]
            length = length or size
        return bytes.fromhex(self.reply(f"m {addr:x} {length}")[1])

    def archive_address(self):
        # Both builds end storage with the same 1968-byte EBT archive.
        if 'gEbtStorage' in SYMS:
            start, size = SYMS['gEbtStorage']
            return start + size - 1968
        return self.read('gPokemonStoragePtr') + 0x83d0

    def inputs(self, sequence):
        for spec in sequence.split():
            keys, duration = re.fullmatch(r"([abtsrludxy]*)([0-9]*)", spec).groups()
            mask = sum(KEYS[k] for k in keys)
            self.send(f"f {mask} {duration or 2}")
            if keys and not duration:
                self.send("f 0 11")

    def state(self):
        sav = self.read("gSaveBlock1Ptr")
        pos = self.read(sav)
        return dict(page=self.read("sUI", True), status=self.read("gSaveFileStatus", True),
                    cb=self.read(SYMS["gMain"][0]+4) & ~1,
                    party=self.read("gPlayerPartyCount", True), counter=self.read("gSaveCounter"),
                    map=self.read(sav+4) & 65535, x=pos & 65535, y=pos >> 16,
                    lang=self.read(self.read("gSaveBlock2Ptr")+0x95, True))

    def shot(self, name, sequence=""):
        self.inputs(sequence)
        row = self.state()
        _, frame, sp = self.reply("s")
        row.update(frame=int(frame), minSp=int(sp, 16))
        print(name, row, flush=True)
        for size in (1, 4):
            path = self.output / (name + ("" if size == 1 else "-4x") + ".png")
            subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", self.path / f"{self.index}.ppm",
                            "-vf", f"scale={240*size}:{160*size}:flags=neighbor",
                            "-frames:v", "1", path], check=True)
        self.index += 1
        return row

    def close(self):
        if self.proc.stdin.closed:
            return
        self.send("q")
        if self.proc.wait(timeout=10):
            raise RuntimeError("mGBA failed")
        self.proc.stdin.close()
        self.proc.stdout.close()


def check(ok, label):
    if not ok:
        raise RuntimeError(label)


def run():
    output = Path(tempfile.mkdtemp(prefix="island-", dir=ROOT/".local"))
    print(output, flush=True)
    samples = {}
    report = {"rom": sha256(ROM.read_bytes()).hexdigest(), "samples": samples}
    header = (ROOT/"game/include/constants/map_groups.h").read_text()
    group = int(re.search(r'MAP_EBT_ISLAND\s*=\s*\(0\s*\|\s*\((\d+)\s*<<', header)[1])
    island = ROOT / "game/data/maps"
    areas = [json.loads((island/n/"map.json").read_text())
             for n in ["EbtIsland", "EbtReception", "EbtStadium", "EbtSelection", "EbtSeviper",
                       "EbtEast", "EbtTower", "EbtArena", "EbtRecords"]]
    for area in areas:
        check(not area["coord_events"], area["name"])
        for entry in area["connections"] or []:
            target = next(item for item in areas if item["id"] == entry["map"])
            check(any(x["map"]==area["id"] for x in target["connections"]), "map connection")
        for event in area["object_events"] + area["bg_events"]:
            check(event["script"].startswith("Ebt_"), event)
        for door in area["warp_events"]:
            target = next(item for item in areas if item["id"] == door["dest_map"])
            back = target["warp_events"][int(door["dest_warp_id"])]
            check(back["dest_map"] == area["id"], door)

    def visit(name, seq, page=8, zone=None, xy=None, lang=None):
        row = game.shot(name, seq)
        samples[name] = row
        check(row["page"] == page and row["party"] == 0, name)
        if zone is not None:
            check(row["map"] == group + (zone << 8), name)
            check(row["cb"] == SYMS["CB2_Overworld"][0], name)
            _, free, largest = game.reply("h %x %x" % SYMS["gHeap"])
            row.update(heapFree=int(free), largestFree=int(largest))
        if xy is not None:
            check((row["x"],row["y"]) == xy, name)
        if lang is not None:
            check(row["lang"] == lang, name)
        return row

    def begin(path, fixture=None):
        sav = path/"fixture.sav"
        if fixture is not None:
            sav.write_bytes(fixture)
        elif sav.exists():
            sav.unlink()
        instance = Game(path, output)
        stack.callback(instance.close)
        return instance

    def resume(tag, fixture, lang=0):
        nonlocal game
        game = begin(path, fixture)
        row = visit(tag+"-continue", "190 s 15", 3, lang=lang)
        check(row["status"] == 1, tag)
        visit(tag+"-loaded", "a 180", zone=0, xy=(47,39), lang=lang)

    with tempfile.TemporaryDirectory(dir=output) as tmp, ExitStack() as stack:
        path = Path(tmp)
        sav = path/"fixture.sav"
        game = begin(path)
        visit("intro", "65", 0)
        visit("title", "115", 1)
        visit("language", "s", 2)
        visit("new", "a", 3)
        visit("male", "a", 4)
        visit("female", "r", 4)
        visit("name-empty", "a s", 5)
        visit("name-long", "t d d l a a a a a a a a", 5)
        visit("name-back", "b b b b b b b b", 4)
        visit("keyboard", "a t u u r", 5)
        visit("confirm", "r r r r a l l l a d l l a s", 6)
        visit("name-edit", "b", 5)
        visit("arrival", "s a 180", zone=0, xy=(47,39), lang=0)
        visit("settings", "s 22", zone=0)
        visit("cancel", "d d d a b", zone=0)
        check(game.read("gSaveCounter") == 0, "cancelled save")
        visit("saved", "a a 470", zone=0)
        check(game.read("gSaveFileStatus", True) == 1 and game.read("gSaveCounter") == 1, "save 1")
        game.close()
        first = sav.read_bytes()
        check(len(first) in (131072,131088), "flash length")
        report["saveBytes"] = len(first)

        resume("fr", first)
        run_pos = visit("arch", WEST, zone=0, xy=(38,22))
        visit("bridge", BRIDGE, zone=0, xy=(8,22))
        visit("seviper", STAIRS, zone=0, xy=(8,20))
        visit("pavilion", "u38 145", zone=4)
        visit("stairs", "d55 140", zone=0)
        game.close()

        resume("garden", first)
        visit("garden", GARDEN + " l29 20 u30 19 u14 19 r 13",
              zone=0, xy=(5,15))
        game.close()
        resume("pike", first)
        visit("pike-guide", FANG + " 180", xy=(5,6))
        visit("pike-saved", "b 155 s 30 d d d a a 480", zone=4)
        check(game.read("gSaveCounter") == 2, "indoor save")
        game.close()
        game = begin(path, sav.read_bytes())
        visit("pike-resumed", "190 s 15 a 180", zone=4, xy=(5,6))
        game.close()

        resume("west", first)
        visit("reception", RECEPTION, zone=1)
        visit("desk", "u12 14 r18 14 a 300", zone=1)
        visit("profile", "a 65", zone=1)
        visit("settings-en", "a 70 d d a y d d a y d d d d a", lang=1)
        returned = visit("exit-west", "b 190 d45 145", zone=0, lang=1)
        check(returned["heapFree"] == samples["arrival"]["heapFree"], "panel memory")
        game.close()

        resume("east", first)
        visit("selection", SELECTION, zone=3)
        visit("exit-east", "d50 145", zone=0)
        game.close()

        resume("north", first)
        visit("stadium", STADIUM_DOOR, zone=2)
        visit("exit-north", "d55 150", zone=0)
        game.close()

        resume("speed", first)
        walk_pos = visit("walk", "bu65 14", zone=0)
        check(run_pos["y"] < walk_pos["y"] < 39, "B slows movement")
        visit("rail", "d120 25", zone=0, xy=(47,41))
        game.close()

        resume("settings", first)
        visit("saved-en", "s 20 a 70 d d a y d d a y d d d d a b 190 s 24 d d d a a 480", zone=0, lang=1)
        check(game.read("gSaveCounter") == 2, "save 2")
        visit("quit-cancel", "a b 35 s 20 d d d d a b", zone=0)
        visit("title-return", "a a 210", 1)
        game.close()
        second = sav.read_bytes()
        resume("en", second, 1)
        visit("english-desk", RECEPTION + " u12 14 r18 14 a 300", zone=1, lang=1)
        game.close()

        game = begin(path)
        visit("new-en", "180 s d a", 3)
        visit("avatar-en", "a", 4)
        visit("name-en", "a t a", 5)
        visit("confirm-en", "s", 6)
        visit("arrival-en", "a 180", zone=0, lang=1)
        game.close()

        # Mutate isolated test copies only. Never open a player's file.
        sector = next(i*4096 for i in range(14,28) if first[i*4096+4084:i*4096+4086] == b"\0\0")
        for reason in ("foreign", "bad-id", "checksum", "future", "partial", "pc-first", "pc-last"):
            raw = bytearray(first[:131072])
            if reason == "foreign":
                raw[:] = b"\xff"*131072
                raw[:4] = b"TEST"
            elif reason == "bad-id":
                raw[sector+4084:sector+4086] = b"\xff\xff"
            elif reason == "checksum":
                raw[sector+14] ^= 1
            elif reason.startswith("pc-"):
                # Valid checksum, but a non-empty slot must never be silently lost.
                target = 5 if reason == "pc-first" else 13
                at = next(i*4096 for i in range(14, 28)
                          if struct.unpack_from("<H", raw, i*4096 + 4084)[0] == target)
                raw[at + (4 if target == 5 else 1859)] = 1
                n = sum(struct.unpack_from("<992I", raw, at)) & 0xffffffff
                struct.pack_into("<H", raw, at+4086, (n + (n >> 16)) & 65535)
            elif reason == "future":
                raw[sector+0x94] += 1
                n = sum(struct.unpack_from("<971I", raw, sector)) & 0xffffffff
                struct.pack_into("<H", raw, sector+4086, (n + (n >> 16)) & 65535)
            else:
                raw[sector:sector+4096] = b"\xff"*4096
            game = begin(path, raw)
            row = visit(reason, "190 s a d a s 25", 7)
            check(row["status"] == 2, reason)
            game.close()
            check(sav.read_bytes()[:131072] == raw, reason+" changed Flash")
    (output/"report.json").write_text(json.dumps(report,indent=2)+"\n")
    print("PASS: title, two profiles, four interiors, controls, two saves, reload and seven protected files")


if __name__ == "__main__":
    run()

