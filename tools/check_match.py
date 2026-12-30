#!/usr/bin/env python3
"""
check_match.py
--------------
Quick disassembly & single-function/module verification helper for Drill Dozer (USA, V49E).

Usage:
    python tools/check_match.py --asm 0x080F8DE4 0x080F8E50
    python tools/check_match.py --module rumble
"""

import argparse
import os
import subprocess
import sys

DEVKITARM_BIN = r"C:\devkitPro\devkitARM\bin"
OBJDUMP = os.path.join(DEVKITARM_BIN, "arm-none-eabi-objdump.exe")


def main():
    ap = argparse.ArgumentParser(description="Inspect Drill Dozer Thumb asm or verify a C module.")
    ap.add_argument("--asm", nargs=2, metavar=("START_HEX", "END_HEX"), help="Disassemble Thumb range from baserom.gba")
    ap.add_argument("--module", help="Build and byte-diff a specific module from config/modules.json")
    args = ap.parse_args()

    if args.asm:
        start, end = args.asm
        cmd = [
            OBJDUMP, "-D", "-b", "binary", "-m", "armv4t", "-M", "force-thumb",
            "--adjust-vma=0x08000000",
            f"--start-address={start}",
            f"--stop-address={end}",
            "baserom.gba",
        ]
        sys.exit(subprocess.call(cmd))

    if args.module:
        sys.exit(subprocess.call([sys.executable, "tools/build_rom.py", "--check-module", args.module]))

    ap.print_help()


if __name__ == "__main__":
    main()
