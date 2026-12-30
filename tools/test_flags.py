#!/usr/bin/env python3
"""
test_flags.py
-------------
Zero-token local CPU helper: tests standard Drill Dozer agbcc flag presets on a
module using a temporary config copy (never mutates config/modules.json).

Usage:
    python tools/test_flags.py input_replay
"""

import argparse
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
    ap = argparse.ArgumentParser()
    ap.add_argument("module", help="Module name to test")
    ap.add_argument("--config", default="config/modules.json")
    ap.add_argument("--symbols", default="config/symbols.ld")
    ap.add_argument("--ext-funcs", default="config/ext_funcs.s")
    ap.add_argument("--build-dir", default="build")
    args = ap.parse_args()

    target = args.module
    with open(args.config, "r", encoding="utf-8") as f:
        orig_cfg = json.load(f)

    idx = next((i for i, m in enumerate(orig_cfg["modules"]) if m["name"] == target), None)
    if idx is None:
        sys.exit(f"Module '{target}' not found in {args.config}")

    os.makedirs(args.build_dir, exist_ok=True)
    tmp_cfg = os.path.join(args.build_dir, "_test_flags_modules.json")
    out_rom = os.path.join(args.build_dir, "_test_flags.gba")
    try:
        for label, flags in PRESETS.items():
            cfg = copy.deepcopy(orig_cfg)
            cfg["modules"][idx]["cflags"] = flags
            with open(tmp_cfg, "w", encoding="utf-8") as f:
                json.dump(cfg, f, indent=2)
            res = subprocess.run(
                [
                    sys.executable, "tools/build_rom.py",
                    "--config", tmp_cfg,
                    "--symbols", args.symbols,
                    "--ext-funcs", args.ext_funcs,
                    "--build-dir", args.build_dir,
                    "--out-rom", out_rom,
                    "--no-progress",
                    "--check-module", target,
                ],
                capture_output=True, text=True,
            )
            summary = next(
                (l for l in res.stdout.splitlines() if l.startswith(("[MATCH]", "[DIFF "))),
                res.stderr.strip().splitlines()[-1] if res.stderr.strip() else "error",
            )
            sz_line = next((l.strip() for l in res.stdout.splitlines() if "Size delta:" in l), "size OK")
            print(f"{label:<13s} -> {summary}  ({sz_line})")
    finally:
        for p in (tmp_cfg, out_rom):
            if os.path.exists(p):
                os.remove(p)


if __name__ == "__main__":
    main()
