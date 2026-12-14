"""The field code trusts the serialized bank offsets and tile palette numbers."""
import unittest

from tools import atlas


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

    def test_confetti_dma(self):
        self.assertEqual((atlas.COAST / 'confetti.bin').stat().st_size,
                         atlas.FRAMES * 4 * 128)


if __name__ == '__main__':
    unittest.main()
