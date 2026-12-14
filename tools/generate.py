"""Validate cup metadata, then generate deterministic ROM data."""
import json
from pathlib import Path
import sys
import unicodedata

KEYS = {1: "low", 2: "small", 3: "middle", 4: "supreme"}


def unique_fields(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate field {key}")
        result[key] = value
    return result


def require(condition, message):
    if not condition:
        raise ValueError(message)


def number(value, low, high):
    return type(value) is int and low <= value <= high


def generate(data):
    require(type(data) is dict and set(data) == {"version", "defaults", "rules"}
            and number(data["version"], 1, 1), "unknown schema")
    d = data["defaults"]
    require(type(d) is dict and set(d) == {"rounds", "initialRetries", "uniqueItems"}
            and number(d["rounds"], 1, 255) and number(d["initialRetries"], 0, 255 - d["rounds"])
            and type(d["uniqueItems"]) is bool, "invalid defaults")
    require(type(data["rules"]) is list, "rules must be an array")
    rows = {}
    for r in data["rules"]:
        require(type(r) is dict and set(r) == {
            "id", "key", "min", "max", "cap", "divisions", "sizePolicy", "fr", "en"
        }, "invalid rule fields")
        idx = r["id"]
        require(type(idx) is int and idx in KEYS and KEYS[idx] == r["key"]
                and idx not in rows, f"invalid or duplicate ID {idx}")
        require(number(r["min"], 1, 100) and number(r["max"], r["min"], 100)
                and (r["cap"] is None or number(r["cap"], 3*r["min"], min(255, 3*r["max"]))),
                f"{idx}: invalid level range or impossible cap")
        require(number(r["divisions"], 1, 255) and type(r["sizePolicy"]) is bool,
                f"{idx}: invalid divisions or policy")
        labels = []
        for lang in ("fr", "en"):
            value = r[lang]
            require(type(value) is str and value.strip() and value.isprintable()
                    and unicodedata.normalize("NFC", value) == value, f"{idx}: invalid {lang}")
            labels.append(json.dumps(value, ensure_ascii=False))
        fields = [idx, r["min"], r["max"], r["cap"] or 0, r["divisions"], d["rounds"],
                  d["initialRetries"], int(d["uniqueItems"]), int(r["sizePolicy"])]
        rows[idx] = "    {" + ", ".join(map(str, fields)) + ", {" + ", ".join(labels) + "}},"
    require(rows.keys() == KEYS.keys(), "missing rule")
    return '\n'.join(['#include "ebt/competition.h"', '',
                      'const struct EbtRule ebtRules[EBT_RULES] = {',
                      *(rows[k] for k in sorted(rows)), '};', ''])


if __name__ == "__main__":
    try:
        text = generate(json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"),
                                   object_pairs_hook=unique_fields))
    except ValueError as exc:
        sys.exit(f"cup data: {exc}")
    Path(sys.argv[2]).write_text(text, encoding="utf-8")
