#!/usr/bin/env python3
"""
analyze_rom.py
--------------
Static analyzer for Drill Dozer (USA, V49E, GBA).
Verifies baserom.gba, maps the code region, discovers Thumb BL targets &
subsystems (GPIO Rumble, Display, Input, Audio/m4a, SRAM, BIOS SWI), and
writes config/functions.csv.
"""

import csv
import hashlib
import os
import struct
import sys
import zlib
from collections import Counter

ROM_BASE = 0x08000000
EXPECTED_SHA1 = "c1058cc2482b91204100cc8515da99aeb06773f5"
EXPECTED_SIZE = 8 * 1024 * 1024
CODE_START = 0x00024C
CODE_END   = 0x0FAB1C


def decode_thumb_bl(rom, off):
    """If off is a 32-bit Thumb BL pair, return target ROM offset, else None."""
    if off + 4 > len(rom):
        return None
    h1, h2 = struct.unpack_from("<HH", rom, off)
    if (h1 & 0xF800) == 0xF000 and (h2 & 0xF800) == 0xF800:
        imm = ((h1 & 0x7FF) << 12) | ((h2 & 0x7FF) << 1)
        if imm & (1 << 22):
            imm -= (1 << 23)
        target = off + 4 + imm
        if 0 <= target < len(rom) and (target & 1) == 0:
            return target
    return None


def find_literal_refs(rom, start, end, targets_dict):
    """Find 4-byte aligned literal-pool references to interesting addresses."""
    hits = {name: [] for name in targets_dict}
    rev = {val: name for name, val in targets_dict.items()}
    for off in range(start & ~3, end, 4):
        val = struct.unpack_from("<I", rom, off)[0]
        if val in rev:
            hits[rev[val]].append(ROM_BASE + off)
    return hits


def main():
    rom_path = sys.argv[1] if len(sys.argv) > 1 else "baserom.gba"
    with open(rom_path, "rb") as f:
        rom = f.read()

    sha1 = hashlib.sha1(rom).hexdigest()
    crc = zlib.crc32(rom) & 0xFFFFFFFF
    title = rom[0xA0:0xAC].decode("ascii", "replace").strip("\x00")
    code = rom[0xAC:0xB0].decode("ascii", "replace")
    maker = rom[0xB0:0xB2].decode("ascii", "replace")

    print(f"ROM:    {rom_path} ({len(rom)} bytes)")
    print(f"Header: title='{title}' code='{code}' maker='{maker}'")
    print(f"CRC32:  {crc:08x}  SHA-1: {sha1}")
    if len(rom) != EXPECTED_SIZE or sha1 != EXPECTED_SHA1:
        sys.exit("ERROR: ROM does not match Drill Dozer (USA) rev 0!")
    print("[OK] Verified clean Drill Dozer (USA) V49E rev 0 ROM!\n")

    # 1. Scan all Thumb BL call targets in code region
    bl_counts = Counter()
    for off in range(CODE_START, CODE_END, 2):
        tgt = decode_thumb_bl(rom, off)
        if tgt is not None and CODE_START <= tgt < CODE_END:
            bl_counts[tgt] += 1

    # Also catch Thumb function pointers (odd addresses pointing into code region)
    fp_counts = Counter()
    for off in range(CODE_START, len(rom) - 4, 4):
        val = struct.unpack_from("<I", rom, off)[0]
        if (val & 1) == 1:
            addr = (val & ~1) - ROM_BASE
            if CODE_START <= addr < CODE_END and (addr & 1) == 0:
                # Filter for plausible Thumb prologues (push {...} or common leaf starts)
                h0 = struct.unpack_from("<H", rom, addr)[0]
                if (h0 & 0xFE00) == 0xB400 or (h0 & 0xF800) in (0x4800, 0x2000, 0x1C00, 0x6800, 0x7800, 0x8800):
                    fp_counts[addr] += 1

    all_starts = sorted(set(bl_counts.keys()) | set(fp_counts.keys()))
    print(f"Discovered {len(bl_counts)} BL targets, {len(fp_counts)} Thumb fn-ptr targets -> {len(all_starts)} unique entries")

    # 2. Subsystem literal-pool landmarks
    landmarks = {
        "GPIO_DATA (Rumble)": 0x080000C4,
        "GPIO_DIR  (Rumble)": 0x080000C6,
        "GPIO_CTRL (Rumble)": 0x080000C8,
        "REG_DISPCNT":        0x04000000,
        "REG_KEYINPUT":       0x04000130,
        "REG_DMA3SAD":        0x040000D4,
        "REG_IE":             0x04000200,
        "REG_IME":            0x04000208,
        "SRAM_START":         0x0E000000,
    }
    hits = find_literal_refs(rom, CODE_START, CODE_END, landmarks)
    print("\n=== Hardware Subsystem Landmarks ===")
    for name, addrs in hits.items():
        sample = ", ".join(f"0x{a:08X}" for a in addrs[:6])
        more = f" (+{len(addrs) - 6} more)" if len(addrs) > 6 else ""
        print(f"  {name:<20s}: {len(addrs):4d} refs  [{sample}{more}]")

    # 3. Export config/functions.csv
    os.makedirs("config", exist_ok=True)
    csv_path = os.path.join("config", "functions.csv")
    with open(csv_path, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["addr", "size", "bl_refs", "fp_refs", "subsystem"])
        for i, off in enumerate(all_starts):
            nxt = all_starts[i + 1] if i + 1 < len(all_starts) else CODE_END
            sz = nxt - off
            sub = "game"
            if off >= 0x0F5EE0 and off < 0x0F86F0:
                sub = "m4a_audio"
            elif off >= 0x0F86F0 and off < 0x0F8964:
                sub = "bios_swi"
            elif off >= 0x0F8964 and off < 0x0F8FB4:
                sub = "sram_lib"
            elif off >= 0x0F8FB4:
                sub = "libgcc_newlib"
            w.writerow([f"0x{ROM_BASE + off:08X}", sz, bl_counts[off], fp_counts[off], sub])
    print(f"\nWrote {csv_path} ({len(all_starts)} entries)")


if __name__ == "__main__":
    main()
