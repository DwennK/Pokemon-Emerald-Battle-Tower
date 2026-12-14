"""Fault injection for the read-only report. No ROM, real profile or strategy."""
from copy import deepcopy
from struct import pack_into, unpack, unpack_from
import unittest
from zlib import crc32

from tools.tests.qualify import bank, inspect_stage


def sectors():
    """Hand-build the two lists of sector markers with a minimal extension."""
    data = bytearray(131072)
    for generation in (1, 2):
        first = (generation % 2) * 14 * 4096
        for key in range(14):
            pos = first + 4096 * key
            checksum = 0
            if key == 13:
                ext = pos + 2000
                pack_into('<4sIBH', data, ext + 4, b'ABT2', generation, 2, 1)
                pack_into('<I', data, ext, crc32(data[ext + 4:ext + 1968]))
                total = sum(unpack_from('<992I', data, pos)) % 2**32
                checksum = (total % 65536 + total // 65536) % 65536
            pack_into('<HHII', data, pos + 4084, key, checksum, 0x08012025, generation)
    return data


def ledger():
    """A toy result sequence with one retry, for ledger tests only."""
    matches = []
    for i in range(9):
        # Win a credit, lose, retry, then complete the eight rounds.
        wins = i if i < 2 else i - 1
        matches.append(dict(
            attempt=0, rival=1+wins, mode=0, skill=1, wonBefore=wins,
            locked=[[100+j, 0] for j in range(6)],
            order=[0, 1, 2], opponentOrder=[1, 2, 3],
            frame=10*i+1, endFrame=10*i+9, at=3*i+1, end=3*i+2,
            outcome=2 if i == 1 else 1, won=wins+int(i != 1),
            turns=3, fainted=(0, 3, 1)[min(i, 2)],
            creditsBefore=int(i == 1), credits=int(i < 2)))
    attempt = dict(index=0, wins=8, status='won', start=[0, 0, 0], end=[27, 90, 0])
    return dict(team=[[str(i), 'NONE'] for i in range(6)], pad=[None]*27,
                stage=0, route=0, frames=90, matches=matches, attempts=[attempt])


class ProofChecks(unittest.TestCase):
    def test_flash_integrity(self):
        data = sectors()
        for generation in (1, 2):
            self.assertEqual(len(bank(data, generation)), 1968)
            self.assertEqual(bank(data, generation), bank(data + bytes(16), generation))
            base = (generation % 2) * 14 * 4096
            for sector in range(14):
                for offset in (0, 4084, 4086, 4088, 4092):
                    with self.subTest(generation=generation, sector=sector, offset=offset):
                        damaged = data.copy()
                        damaged[base + 4096 * sector + offset] ^= 1
                        with self.assertRaises(ValueError):
                            bank(damaged, generation)
        with self.assertRaisesRegex(ValueError, 'length'):
            bank(data[:-1], 2)

    def test_archive_crc(self):
        data = sectors()
        pos = 4096 * 13
        # Keep the native sum exactly equal by exchanging two extension words.
        a, b = pos + 2000, pos + 2600
        data[a:a+4], data[b:b+4] = data[b:b+4], data[a:a+4]
        with self.assertRaisesRegex(ValueError, 'CRC'):
            bank(data, 2)

    def test_retry_accounting(self):
        opponents = set()
        record, totals = inspect_stage(ledger(), 0, opponents)
        self.assertEqual(opponents, set(range(1, 9)))
        self.assertEqual(unpack('<HHHBB', record), (1, 1, 27, 8, 1))
        self.assertEqual(dict(totals), dict(attempts=1, wins=8, losses=1, turns=27, retries=1, perfect=1))

    def test_lost_trial_is_never_a_title(self):
        data = ledger()
        data['matches'] = data['matches'][:1]
        data['matches'][0].update(outcome=2, won=0, fainted=3, credits=0)
        data['attempts'][0].update(status='lost', wins=0)
        with self.assertRaisesRegex(ValueError, 'title'):
            inspect_stage(data, 0, set())
        record, totals = inspect_stage(data, 0, set(), complete=False)
        self.assertIsNone(record)
        self.assertEqual(dict(totals), dict(attempts=1, losses=1, turns=3))
        with self.assertRaisesRegex(ValueError, 'title'):
            inspect_stage(ledger(), 0, set(), complete=False)

    def test_invalid_proofs(self):
        data = ledger()
        for key, value in (
                ('attempt', 1), ('wonBefore', 0), ('won', 1), ('rival', 3),
                ('frame', 19), ('end', 27), ('creditsBefore', 1), ('credits', 1),
                ('turns', 0), ('mode', 1), ('outcome', 4), ('fainted', -1),
                ('order', [1, 1, 2]), ('opponentOrder', [3, 4, 6]),
                ('locked', [[200+i, 0] for i in range(6)])):
            with self.subTest(field=key):
                copy = deepcopy(data)
                copy['matches'][2][key] = value
                with self.assertRaises(ValueError):
                    inspect_stage(copy, 0, set())


if __name__ == '__main__':
    unittest.main()
