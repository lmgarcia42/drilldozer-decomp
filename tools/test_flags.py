#!/usr/bin/env python3
"""
test_flags.py
-------------
Zero-token local CPU helper: tests standard Drill Dozer agbcc flag presets on a
module using a temporary config copy (never mutates config/modules.json).

Usage:
    python tools/test_flags.py input_replay
"""

import copy
import json
import os
import subprocess
import sys

PRESETS = {
    "O2+prologue": ["-mthumb-interwork", "-Wimplicit", "-Wparentheses", "-O2", "-fhex-asm", "-fprologue-bugfix"],
    "O2_no_pb":    ["-mthumb-interwork", "-Wimplicit", "-Wparentheses", "-O2", "-fhex-asm"],
    "O1+prologue": ["-mthumb-interwork", "-Wimplicit", "-Wparentheses", "-O1", "-fhex-asm", "-fprologue-bugfix"],
    "O1_no_pb":    ["-mthumb-interwork", "-Wimplicit", "-Wparentheses", "-O1", "-fhex-asm"],
    "O2_no_iw":    ["-mno-thumb-interwork", "-Wimplicit", "-Wparentheses", "-O2", "-fhex-asm", "-fprologue-bugfix"],
}


def main():
    if len(sys.argv) < 2:
        sys.exit("Usage: python tools/test_flags.py <module_name>")
    target = sys.argv[1]
    with open("config/modules.json", "r", encoding="utf-8") as f:
        orig_cfg = json.load(f)

    idx = next((i for i, m in enumerate(orig_cfg["modules"]) if m["name"] == target), None)
    if idx is None:
        sys.exit(f"Module '{target}' not found in config/modules.json")

    os.makedirs("build", exist_ok=True)
    tmp_cfg = os.path.join("build", "_test_flags_modules.json")
    try:
        for label, flags in PRESETS.items():
            cfg = copy.deepcopy(orig_cfg)
            cfg["modules"][idx]["cflags"] = flags
            with open(tmp_cfg, "w", encoding="utf-8") as f:
                json.dump(cfg, f, indent=2)
            res = subprocess.run(
                [sys.executable, "tools/build_rom.py", "--config", tmp_cfg, "--check-module", target],
                capture_output=True, text=True,
            )
            summary = next(
                (l for l in res.stdout.splitlines() if l.startswith(("[MATCH]", "[DIFF "))),
                res.stderr.strip().splitlines()[-1] if res.stderr.strip() else "error",
            )
            sz_line = next((l.strip() for l in res.stdout.splitlines() if "Size delta:" in l), "size OK")
            print(f"{label:<13s} -> {summary}  ({sz_line})")
    finally:
        if os.path.exists(tmp_cfg):
            os.remove(tmp_cfg)


if __name__ == "__main__":
    main()
