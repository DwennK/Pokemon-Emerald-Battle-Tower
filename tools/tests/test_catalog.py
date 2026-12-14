import unittest
from unittest.mock import patch
from tools import gen3 as g
from tools import catalog as c


class CatalogTests(unittest.TestCase):
    def test_resources(self):
        names = c.names()
        self.assertEqual(len(names), 386)
        self.assertEqual(len(set(n[0] for n in names)), 386)
        self.assertTrue(all(max(len(a), len(b)) <= 10 for _, a, b in names))
        self.assertEqual(names[251][0], 277)  # Internal index differs from national number.
        self.assertEqual(names[-1][1], "Deoxys")
        self.assertEqual(g.items["LEFTOVERS"], 200)
        for key in g.dex:
            self.assertTrue(g.learnset(key) and g.learnset(key) <= g.moves.keys())
            self.assertTrue(all(t in g.types for t in g.type_pair(key)))
            self.assertEqual(len(g.talents(key)), 2)

    def test_bounds(self):
        for cup in c.CUPS["rules"]:
            allowed = [key for key in g.dex if c.approved(key, cup)]
            self.assertGreaterEqual(len(allowed), 6)
            if cup["key"] == 'low':
                self.assertIn('SEVIPER', allowed)
                self.assertNotIn('MEWTWO', allowed)
            if cup["key"] == 'small':
                self.assertIn('PICHU', allowed)
                self.assertNotIn('PIKACHU', allowed)
                self.assertNotIn('ONIX', allowed)
                self.assertNotIn('MEW', allowed)
            if cup["key"] == 'supreme':
                self.assertEqual(allowed, g.dex)

    def test_invalid_moves_ability_and_price(self):
        valid = 'SQUIRTLE 100 wall 0 SURF ICE_BEAM RAPID_SPIN YAWN'
        for line in (valid[:-5], valid.replace('YAWN','SURF'), valid.replace('YAWN','SPORE'),
                     valid.replace(' 0 ', ' 1 '), valid.replace('100', '106'), valid.replace('wall', 'unknown')):
            with self.subTest(line=line), patch.object(g, 'rows', return_value=[line]):
                with self.assertRaises(AssertionError):
                    c.kits()

    def test_invalid_ev(self):
        for ev in ((255, 255, 1, 0, 0, 0), (256, 0, 0, 0, 0, 0), (-1, 0, 0, 0, 0, 0)):
            with self.subTest(ev=ev), patch.dict(c.PROFILES, wall=("BOLD", ev)):
                with self.assertRaises(AssertionError):
                    c.rental('SQUIRTLE', c.CUPS["rules"][0], c.kits()['SQUIRTLE'])

    def test_determinism(self):
        kits = c.kits()
        seen = set()
        for rule in c.CUPS["rules"]:
            for key, kit in kits.items():
                if c.approved(key, rule):
                    s = c.rental(key, rule, kit)
                    self.assertNotIn(s['id'], seen)
                    seen.add(s['id'])
                    self.assertEqual(s, c.rental(key, rule, kit))
                    self.assertEqual(s['pid'] % 25, s['nature'])
                    self.assertEqual(len(s['moves']), 4)
                    self.assertEqual(len(s['ev']), 6)
                    self.assertTrue(all(0 <= x < 32 for x in s['iv']))
