#!/usr/bin/env python3
"""
build_rom.py
------------
Builds drilldozer.gba by compiling all active C modules in config/modules.json
with pret/agbcc + devkitARM, assembling untouched ROM slices from baserom.gba,
linking in exact ROM order, and verifying a 100% byte-identical SHA-1 match.

Usage:
    python tools/build_rom.py
    python tools/build_rom.py --check-module rumble
"""

import argparse
import datetime
import hashlib
import json
import os
import subprocess
import sys

ROM_BASE = 0x08000000
DEVKITARM_BIN = r"C:\devkitPro\devkitARM\bin"
CPP = os.path.join(DEVKITARM_BIN, "arm-none-eabi-cpp.exe")
AS = os.path.join(DEVKITARM_BIN, "arm-none-eabi-as.exe")
LD = os.path.join(DEVKITARM_BIN, "arm-none-eabi-ld.exe")
OBJCOPY = os.path.join(DEVKITARM_BIN, "arm-none-eabi-objcopy.exe")
OBJDUMP = os.path.join(DEVKITARM_BIN, "arm-none-eabi-objdump.exe")
AGBCC = os.path.join("tools", "agbcc.exe")


def run(cmd, stdin_data=None):
    res = subprocess.run(cmd, input=stdin_data, capture_output=True)
    if res.returncode != 0:
        sys.stderr.write(f"Command failed: {' '.join(cmd)}\n")
        if res.stderr:
            sys.stderr.write(res.stderr.decode("utf-8", "replace"))
        sys.exit(res.returncode)
    return res.stdout


def compile_module(mod, default_cflags, build_dir="build"):
    obj_dir = os.path.join(build_dir, "obj")
    os.makedirs(obj_dir, exist_ok=True)
    name = mod["name"]
    src = mod["src"]
    cflags = mod.get("cflags", default_cflags)

    i_path = os.path.join(obj_dir, f"{name}.i")
    s_path = os.path.join(obj_dir, f"{name}.s")
    o_path = os.path.join(obj_dir, f"{name}.o")
    h_path = os.path.join(obj_dir, f"{name}.hash")

    # 1. Preprocess with arm-none-eabi-cpp
    pp = run([CPP, "-nostdinc", "-Iinclude", src])
    cc = mod.get("cc", AGBCC)
    cache_key = hashlib.sha256(pp + b"\0" + cc.encode() + b"\0" + " ".join(cflags).encode()).hexdigest()
    if os.path.exists(o_path) and os.path.exists(s_path) and os.path.exists(h_path):
        with open(h_path, "r", encoding="utf-8") as hf:
            if hf.read().strip() == cache_key:
                return o_path

    with open(i_path, "wb") as f:
        f.write(pp)

    # 2. Compile with pret/agbcc (or per-module cc such as tools/old_agbcc.exe)
    if not os.path.exists(cc):
        sys.exit(f"ERROR: {cc} not found for module '{name}'.")
    env = os.environ.copy()
    env["PATH"] = r"C:\devkitPro\msys2\usr\bin;" + env.get("PATH", "")
    res = subprocess.run([cc] + cflags + ["-o", s_path, i_path], env=env, capture_output=True)
    if res.returncode != 0:
        sys.stderr.write(f"agbcc failed on {src}:\n{res.stderr.decode('utf-8', 'replace')}")
        sys.exit(res.returncode)

    # Ensure zero-padded 4-byte alignment at end of translation unit (matches GBA ROM)
    with open(s_path, "a", encoding="utf-8") as f:
        f.write("\n\t.align 2, 0\n")

    # 3. Assemble with arm-none-eabi-as
    run([AS, "-mcpu=arm7tdmi", "-mthumb-interwork", "-o", o_path, s_path])
    with open(h_path, "w", encoding="utf-8") as hf:
        hf.write(cache_key)
    return o_path


def disasm_bytes(path, vma, start_off, end_off):
    out = run([
        OBJDUMP, "-D", "-b", "binary", "-m", "armv4t", "-M", "force-thumb",
        f"--adjust-vma=0x{vma:08X}",
        f"--start-address=0x{vma + start_off:08X}",
        f"--stop-address=0x{vma + end_off:08X}",
        path,
    ])
    return out.decode("utf-8", "replace").splitlines()


def check_module_diff(mod, built_rom_path, baserom_path):
    start = int(mod["start"], 16) - ROM_BASE
    end = int(mod["end"], 16) - ROM_BASE
    with open(baserom_path, "rb") as f:
        f.seek(start)
        orig = f.read(end - start)
    with open(built_rom_path, "rb") as f:
        f.seek(start)
        built = f.read(end - start)

    if orig == built:
        if "rodata_start" in mod and "rodata_end" in mod:
            r_start = int(mod["rodata_start"], 16) - ROM_BASE
            r_end = int(mod["rodata_end"], 16) - ROM_BASE
            with open(baserom_path, "rb") as f:
                f.seek(r_start)
                r_orig = f.read(r_end - r_start)
            with open(built_rom_path, "rb") as f:
                f.seek(r_start)
                r_built = f.read(r_end - r_start)
            if r_orig != r_built:
                rdiffs = sum(1 for a, b in zip(r_orig, r_built) if a != b)
                print(f"[DIFF ] {mod['name']}.rodata ({mod['rodata_start']}..{mod['rodata_end']}): {rdiffs}/{len(r_orig)} bytes differ")
                return False
        print(f"[MATCH] {mod['name']} ({mod['start']}..{mod['end']}, {len(orig)} bytes identical!)")
        return True

    diffs = sum(1 for a, b in zip(orig, built) if a != b)
    print(f"[DIFF ] {mod['name']} ({mod['start']}..{mod['end']}): {diffs}/{len(orig)} bytes differ")
    a_lines = [l for l in disasm_bytes(baserom_path, ROM_BASE, start, end) if l.strip().startswith("80")]
    b_lines = [l for l in disasm_bytes(built_rom_path, ROM_BASE, start, end) if l.strip().startswith("80")]
    shown = 0
    for al, bl in zip(a_lines, b_lines):
        if al != bl:
            print(f"  ORIG : {al}")
            print(f"  BUILT: {bl}")
            shown += 1
            if shown >= 20:
                print("  ... (more diffs truncated)")
                break
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check-module", help="Print detailed asm diff for a specific module if mismatched")
    ap.add_argument("--config", default="config/modules.json", help="Path to modules config JSON")
    ap.add_argument("--symbols", default="config/symbols.ld", help="Path to symbols linker script")
    ap.add_argument("--ext-funcs", default="config/ext_funcs.s", help="Path to external Thumb funcs asm")
    ap.add_argument("--build-dir", default="build", help="Isolated build directory")
    ap.add_argument("--out-rom", default="drilldozer.gba", help="Output ROM path")
    ap.add_argument("--no-progress", action="store_true", help="Do not overwrite docs/PROGRESS.md")
    args = ap.parse_args()

    if not os.path.exists("baserom.gba"):
        sys.exit("ERROR: baserom.gba not found in repo root.")
    if not os.path.exists(AGBCC):
        sys.exit(f"ERROR: {AGBCC} not found. Build pret/agbcc first.")

    with open(args.config, "r", encoding="utf-8") as f:
        cfg = json.load(f)

    rom_size = cfg["rom_size"]
    default_cflags = cfg["default_cflags"]
    modules = sorted(cfg["modules"], key=lambda m: int(m["start"], 16))
    build_dir = args.build_dir
    build_posix = build_dir.replace("\\", "/")

    # Compile all active C modules
    obj_map = {}
    for m in modules:
        obj_map[m["name"]] = compile_module(m, default_cflags, build_dir)

    # Generate untouched binary slice assembly + linker script
    os.makedirs(build_dir, exist_ok=True)
    placements = []
    total_c_bytes = 0
    for m in modules:
        m_start = int(m["start"], 16) - ROM_BASE
        m_end = int(m["end"], 16) - ROM_BASE
        o_posix = obj_map[m["name"]].replace("\\", "/")
        total_c_bytes += (m_end - m_start)
        if ("rodata_start" in m) != ("rodata_end" in m):
            sys.exit(f"ERROR: Module '{m['name']}' must specify both rodata_start and rodata_end.")
        if "rodata_start" in m and "rodata_end" in m:
            r_start = int(m["rodata_start"], 16) - ROM_BASE
            r_end = int(m["rodata_end"], 16) - ROM_BASE
            placements.append((m_start, m_end, f"        {o_posix}(.text);"))
            placements.append((r_start, r_end, f"        {o_posix}(.rodata);"))
        else:
            placements.append((m_start, m_end, f"        {o_posix}(.text .rodata);"))

    placements.sort(key=lambda p: p[0])

    slice_asm = []
    ld_sections = []
    cursor = 0
    slice_idx = 0

    for p_start, p_end, ld_line in placements:
        if p_start < cursor:
            sys.exit(f"ERROR: Overlapping placement at 0x{ROM_BASE + p_start:08X} (cursor 0x{ROM_BASE + cursor:08X})")
        if p_start > cursor:
            sec = f".rom_slice_{slice_idx}"
            slice_asm.append(f'.section {sec}, "ax"\n.incbin "baserom.gba", 0x{cursor:X}, 0x{p_start - cursor:X}\n')
            ld_sections.append(f"        {build_posix}/slices.o({sec});")
            slice_idx += 1
        ld_sections.append(ld_line)
        cursor = p_end

    if cursor < rom_size:
        sec = f".rom_slice_{slice_idx}"
        slice_asm.append(f'.section {sec}, "ax"\n.incbin "baserom.gba", 0x{cursor:X}, 0x{rom_size - cursor:X}\n')
        ld_sections.append(f"        {build_posix}/slices.o({sec});")

    slices_s = os.path.join(build_dir, "slices.s")
    slices_o = os.path.join(build_dir, "slices.o")
    ext_o = os.path.join(build_dir, "ext_funcs.o")
    ld_path = os.path.join(build_dir, "ld_script.ld")
    map_path = os.path.join(build_dir, "drilldozer.map")
    elf_path = os.path.join(build_dir, "drilldozer.elf")

    with open(slices_s, "w", encoding="utf-8") as f:
        f.write("\n".join(slice_asm))
    run([AS, "-mcpu=arm7tdmi", "-o", slices_o, slices_s])
    ext_args = []
    if os.path.exists(args.ext_funcs):
        run([AS, "-mcpu=arm7tdmi", "-mthumb-interwork", "-o", ext_o, args.ext_funcs])
        ext_args = [ext_o]

    symbols_posix = args.symbols.replace("\\", "/")
    ld_script = (
        f"INCLUDE {symbols_posix}\n"
        "SECTIONS {\n"
        "    . = 0x08000000;\n"
        "    .rom : {\n"
        + "\n".join(ld_sections)
        + "\n    }\n"
        "    /DISCARD/ : { *(.comment) *(.ARM.attributes) *(.note*) }\n"
        "}\n"
    )
    with open(ld_path, "w", encoding="utf-8") as f:
        f.write(ld_script)

    run([LD, "-T", ld_path, "-Map", map_path, "-o", elf_path] + ext_args)
    out_dir = os.path.dirname(args.out_rom)
    if out_dir:
        os.makedirs(out_dir, exist_ok=True)
    run([OBJCOPY, "-O", "binary", elf_path, args.out_rom])

    with open(args.out_rom, "rb") as f:
        built = f.read()
    sha1 = hashlib.sha1(built).hexdigest()

    code_total = int(cfg["code_end"], 16) - int(cfg["code_start"], 16)
    pct = (total_c_bytes / code_total) * 100.0

    ok_all = True
    for m in modules:
        if args.check_module is None or args.check_module == m["name"]:
            if not check_module_diff(m, args.out_rom, "baserom.gba"):
                ok_all = False

    print(f"\nBuilt {args.out_rom} ({len(built)} bytes)  SHA-1: {sha1}")
    if len(built) == rom_size and sha1 == cfg["rom_sha1"]:
        print(f"[OK] MATCH: All {rom_size} bytes are 100% identical to baserom.gba!")
        print(f"Progress: {total_c_bytes} / {code_total} code bytes ({pct:.3f}%) in {len(modules)} matched C module(s).")
        if args.check_module is None and not args.no_progress:
            os.makedirs("docs", exist_ok=True)
            now = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
            lines = [
                "# Drill Dozer (USA, V49E) — Verified Decompilation Progress\n",
                f"- **Updated:** {now}",
                f"- **Full-ROM Check:** `MATCH` (`{rom_size}` bytes, SHA-1 `{sha1}`)",
                f"- **Matched Code:** **{total_c_bytes:,} / {code_total:,} bytes ({pct:.3f}%)** across **{len(modules)}** clean subsystem module(s)\n",
                "| Module | Source | ROM Range | Bytes | Status |",
                "|---|---|---|---:|---|",
            ]
            for m in modules:
                sz = int(m["end"], 16) - int(m["start"], 16)
                lines.append(f"| `{m['name']}` | `{m['src']}` | `{m['start']}..{m['end']}` | {sz:,} | MATCH |")
            with open("docs/PROGRESS.md", "w", encoding="utf-8") as pf:
                pf.write("\n".join(lines) + "\n")
    else:
        print(f"[FAIL] ROM mismatch! Expected {rom_size} bytes, SHA-1 {cfg['rom_sha1']}")
        if len(built) != rom_size:
            print(f"       Size delta: {len(built) - rom_size:+d} bytes (check module end address/size)")
        sys.exit(1)


if __name__ == "__main__":
    main()
