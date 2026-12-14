"""Review the authored roster and display contracts independently of the AI."""
from itertools import combinations
from pathlib import Path
import re
import unittest

from tools import catalog, encounters, gen3, language


TYPE_BOOSTS = dict(zip(
    ('SILK_SCARF BLACK_BELT SHARP_BEAK POISON_BARB SOFT_SAND HARD_STONE SILVER_POWDER '
     'SPELL_TAG METAL_COAT CHARCOAL MYSTIC_WATER MIRACLE_SEED MAGNET TWISTED_SPOON '
     'NEVER_MELT_ICE DRAGON_FANG BLACK_GLASSES').split(),
    ('NORMAL FIGHTING FLYING POISON GROUND ROCK BUG GHOST STEEL FIRE WATER GRASS '
     'ELECTRIC PSYCHIC ICE DRAGON DARK').split()))


def attack_types(index, entry):
    results = set()
    for move in entry[3]:
        info = gen3.move_info[move]
        if move == 'HIDDEN_POWER':
            # The type is encoded by the real IVs, not by the Normal label.
            bits = sum((v & 1) << i for i,v in enumerate(index['iv']))
            results.add('FIGHTING FLYING POISON GROUND ROCK BUG GHOST STEEL FIRE WATER GRASS ELECTRIC PSYCHIC ICE DRAGON DARK'.split()[bits*15//63])
        elif int(gen3.field(info,'power')) > 1 or move in ('RETURN','FRUSTRATION','FLAIL','REVERSAL'):
            results.add(gen3.field(info,'type')[5:])
    return results


class AuthoredTeams(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.kits = catalog.kits()
        cls.rows = list(gen3.rows('encounters.txt'))

    def test_calendar_and_roster_coverage(self):
        teams = encounters.read_rosters(catalog, self.kits, catalog.gear())
        encounters.validate_calendar(teams)
        self.assertEqual(len(teams),236)
        self.assertEqual({row['arena'] for row in teams.values()},set(range(10)))
        self.assertEqual({row['ai'] for row in teams.values()},set(range(6)))
        self.assertEqual({row['style'] for row in teams.values()},set(encounters.STYLES))
        for row in self.rows[::4]:
            idx, rule, _, _, _, _, _, six = row.split('|')
            cup = catalog.CUPS['rules'][int(rule)-1]
            levels = [cup['min'] + int((self.kits[s.split(':')[0]][0]+'0')[int(rule)-1]) for s in six.split()]
            for position in range(6):
                # Select any two compatible partners for this member.
                costs = levels[:position]+levels[position+1:]
                self.assertTrue(any(not cup['cap'] or levels[position]+a+b<=cup['cap']
                                    for a,b in combinations(costs,2)),(idx,position))

    def test_move_and_item_compatibility(self):
        for row in self.rows[::4]:
            idx, rule, _, _, style, _, _, six = row.split('|')
            cup = catalog.CUPS['rules'][int(rule)-1]
            techniques = set()
            for member in six.split():
                key, _, held = member.partition(':')
                kit = self.kits[key]
                types = attack_types(catalog.rental(key,cup,kit),kit)
                techniques.update(kit[3])
                techniques.add(gen3.talents(key)[kit[2]])
                if held in TYPE_BOOSTS:
                    self.assertIn(TYPE_BOOSTS[held],types,(idx,key,held))
                # Use the third-generation split by type. A passed stat
                # boost can have value even on a user without direct damage.
                if held=='CHOICE_BAND' or (held=='LIECHI_BERRY' and 'BATON_PASS' not in kit[3]):
                    self.assertTrue(any(gen3.types[t]<gen3.types['FIRE'] for t in types),(idx,key))
                if held=='PETAYA_BERRY' and 'BATON_PASS' not in kit[3]:
                    self.assertTrue(any(gen3.types[t]>=gen3.types['FIRE'] for t in types),(idx,key))
            theme = dict(sun='SUNNY_DAY DROUGHT CHLOROPHYLL SOLAR_BEAM SYNTHESIS',
                         rain='RAIN_DANCE DRIZZLE SWIFT_SWIM RAIN_DISH THUNDER',
                         sand='SAND_STREAM SANDSTORM SAND_VEIL',
                         frost='ICE_BEAM HAIL BLIZZARD',relay='BATON_PASS').get(style)
            if theme:
                self.assertTrue(techniques.intersection(theme.split()),(idx,style))

    def test_rival_lines(self):
        for i, line in enumerate(self.rows):
            if i%4:
                for value in line.split('|'):
                    self.assertLessEqual(language.width(value,'SmallNarrow'),212,(i,value))

    def test_island_lines(self):
        paths = Path(__file__).resolve().parents[2]/'pokeemerald/data/maps'
        lines = []
        for path in paths.glob('Ebt*/scripts.inc'):
            for text in re.findall(r'\.string "([^"]*)\$"',path.read_text()):
                for phrase in text.split(r'\n'):
                    self.assertLessEqual(language.width(phrase),208,(path,phrase))
                    lines.append(phrase)
        self.assertTrue(lines)

    def test_controls_and_buffers(self):
        for row in gen3.rows('strings.txt'):
            key, french, english = row.split('|')
            if 'HINT' in key:
                for hint in (french,english):
                    self.assertLessEqual(language.width(hint,'Small'),238,(key,hint))
        for fn, pos in [('moves.txt',1),('abilities.txt',1),('equipment.txt',3)]:
            for row in gen3.rows(fn):
                for label in row.split('|')[pos:pos+2]:
                    self.assertLessEqual(len(label)+2,16,label)


if __name__=='__main__':
    unittest.main()
