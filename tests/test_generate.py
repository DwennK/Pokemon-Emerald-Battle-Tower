import json
from pathlib import Path
import unittest

from tools.generate import generate, unique_fields


class CupData(unittest.TestCase):
    def setUp(self):
        self.data = json.loads(Path("game/data/ebt/source/cups.json").read_text(encoding="utf-8"),
                               object_pairs_hook=unique_fields)

    def test_order_independent(self):
        expected = generate(self.data)
        self.data["rules"].reverse()
        self.assertEqual(generate(self.data), expected)

    def test_duplicate_field(self):
        with self.assertRaises(ValueError):
            json.loads('{"id": 1, "id": 2}', object_pairs_hook=unique_fields)

    def test_invalid_rule(self):
        for key, value in [("min", True), ("max", 14), ("cap", 44), ("cap", 61),
                           ("fr", " "), ("en", "a\nb"), ("divisions", 0), ("id", 4),
                           ("key", "supreme"), ("sizePolicy", 1), ("extra", None)]:
            with self.subTest(key=key, value=value), self.assertRaises(ValueError):
                generate({**self.data, "rules": [{**self.data["rules"][0], key: value},
                                                *self.data["rules"][1:]]})

    def test_incomplete(self):
        self.data["rules"].pop()
        with self.assertRaises(ValueError):
            generate(self.data)

    def test_duplicate_rule(self):
        self.data["rules"].append(self.data["rules"][0])
        with self.assertRaises(ValueError):
            generate(self.data)

    def test_retry_overflow(self):
        self.data["defaults"]["initialRetries"] = 248
        with self.assertRaises(ValueError):
            generate(self.data)
