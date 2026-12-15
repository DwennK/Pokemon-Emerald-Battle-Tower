"""The field code trusts the serialized bank offsets and tile palette numbers."""
import json
from pathlib import Path
import re
import unittest

from game.tools.island_objects import select
from tools import atlas, pack_island_map

GAME = Path(__file__).resolve().parents[1] / "game"
MAPS = GAME / "data/maps"


class CoastalBanks(unittest.TestCase):
    def test_cartridge_bounds(self):
        for route in ('sun', 'moon'):
            with self.subTest(route=route):
                palette, tiles, index = atlas.load(route)
                self.assertEqual(len(palette), 13 * 16)
                self.assertLess(max(palette), 0x8000)
                self.assertEqual(len(index), atlas.WIDTH * atlas.HEIGHT)
                count, remainder = divmod(len(tiles), 128)
                self.assertEqual(remainder, 0)
                self.assertLess(count, 0x8000)
                used = set()
                dynamic = 0
                for bank, shades in index:
                    offset = bank & 0x7fff
                    frames = atlas.FRAMES if bank & 0x8000 else 1
                    dynamic += int(frames > 1)
                    self.assertLessEqual(offset + frames, count)
                    used.update(range(offset, offset + frames))
                    for i in range(4):
                        self.assertLess((shades >> (i * 4)) & 15, 13)
                self.assertGreater(dynamic, 0)
                self.assertEqual(len(used), count)
                # The coastal BG is opaque. A zero nibble would show the backdrop.
                self.assertTrue(all(b >> 4 and b & 15 for b in tiles))

    def test_island_map(self):
        data = (GAME / 'data/ebt/stage/island_map.bin').read_bytes()
        self.assertEqual(len(data), 896 + 2*(480 + 240*112))
        self.assertEqual(data, pack_island_map.build())
        for offset in (896, 896 + 480 + 240*112):
            pixels = data[offset+480:offset+480+240*112]
            self.assertGreaterEqual(min(pixels), 16)  # Keep BG0's UI palette.
            self.assertEqual({p//16 for p in pixels if p >= 128}, set(range(8,16)))

    def test_confetti_dma(self):
        self.assertEqual((atlas.COAST / 'confetti.bin').stat().st_size,
                         atlas.FRAMES * 4 * 128)


class IslandEvents(unittest.TestCase):
    def test_field_dispatch(self):
        # The offline input loop has no step scripts, trainers or wild encounters.
        groups = json.loads((MAPS / "map_groups.json").read_text())
        specials = (GAME / "data/specials.inc").read_text().split(".set EBT_SPECIALS, 1")[1]
        enabled = set(re.findall(r"def_special\s+(\w+)", specials))
        commands = (GAME / "data/script_cmd_table.inc").read_text()
        disabled = set(re.findall(r"ScrCmd_(\w+), adventure=1", commands))
        for name in groups["gMapGroup_Ebt"]:
            with self.subTest(area=name):
                area = json.loads((MAPS / name / "map.json").read_text())
                self.assertFalse(area["coord_events"])
                for actor in area["object_events"]:
                    self.assertEqual(actor["trainer_type"], "TRAINER_TYPE_NONE")
                script = MAPS / name / "scripts.inc"
                if script.exists():
                    source = script.read_text()
                    calls = re.findall(r"^\s*special(?:var\s+\w+,)?\s+(\w+)", source, re.M)
                    self.assertFalse(set(calls) - enabled)
                    self.assertFalse(set(re.findall(r"^\s*(\w+)", source, re.M)) & disabled)

    def test_linked_sprites(self):
        source = GAME / "src/data/object_events/object_event_graphics_info_pointers.h"
        table = select(source, MAPS)
        linked = re.findall(r"\[(OBJ_EVENT_GFX_\w+)\]\s*=", table)
        expected = {"OBJ_EVENT_GFX_BRENDAN_NORMAL", "OBJ_EVENT_GFX_MAY_NORMAL"}
        for name in json.loads((MAPS / "map_groups.json").read_text())["gMapGroup_Ebt"]:
            area = json.loads((MAPS / name / "map.json").read_text())
            expected.update(actor["graphics_id"] for actor in area["object_events"])
        self.assertCountEqual(linked, expected)


if __name__ == '__main__':
    unittest.main()
