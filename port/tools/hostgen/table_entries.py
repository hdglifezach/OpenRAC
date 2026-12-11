#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 the OpenRAC contributors
"""The routines the game reaches through its data at an address inside a function the catalogue
joined them to, as a table hostgen reads without the disc (hostgen.json "table_entries").

    python3 port/tools/hostgen/table_entries.py --game port/game/rac4-ntsc/hostgen.json \\
        --exe <retail executable> --dump <level dumps> --out port/game/rac4-ntsc/tables/table_entries.tsv

A level's catalogue sizes a routine to the next one it found, and a routine that only a table
reaches (a moby class's interface, a callback list) starts inside it: rac4's 0x003ED690, a leaf
that clears a bit of a halfword, 8 bytes into func_L02_003ED688 behind two dead words, and
0x004B14B8, which the qmfc2 stub at func_L01_004FD490 runs into. The call finds no function ("call
to code address X, which no function of the port has") and is skipped.

This reads each level's data for words that hold an address strictly inside a function the
catalogue places in that level (word aligned, not a word of a jump table the code indexes), and
keeps those whose code is a routine's own (entry_frame): from there to its jr $ra the stack comes
back to where it was, and no load or store reads the stack before the routine sets up its own
frame. A label inside a function, which is what most such words are (a switch's case, the saved
return of a call), works in the frame of the function around it, and is left out. A label inside
a leaf, which has no frame, is kept when a word holds it: an entry no call reaches, translated for
nothing. It writes addresses only, no bytes of the disc.

Columns: the routine's name (func_LNN_ADDR at its first place), its places (NN:ADDR, the copies
of one routine at one offset into one catalogue function joined), the function around it and
where in it, and where the first word that holds it is.
"""
from __future__ import annotations

import argparse
import bisect
import struct
import sys
from pathlib import Path

import no_c
import retail

COLUMNS = ["name", "places", "inside", "held"]

LOADS_STORES = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x28, 0x29, 0x2B, 0x31, 0x35, 0x37, 0x39, 0x3D, 0x3F, 0x1E, 0x1F}


def entry_frame(word, addr: int, limit: int = 200) -> bool:
    """Whether the code at addr is a routine's own: along its straight line (unconditional
    branches followed, conditional ones not taken) to its jr $ra and that delay slot, no load or
    store from $sp before an addiu $sp, $sp, -N, and $sp back where it was. word(addr) is the
    program's code word there, or None outside it."""
    pc, net, framed, seen = addr, 0, False, set()

    def stack_step(w: int) -> bool:
        nonlocal net, framed
        if w >> 26 == 9 and (w >> 21) & 31 == 29 and (w >> 16) & 31 == 29:
            imm = w & 0xFFFF
            imm = imm - 0x10000 if imm & 0x8000 else imm
            framed = framed or imm < 0
            net += imm
            return net <= 0
        return not ((w >> 26) in LOADS_STORES and (w >> 21) & 31 == 29 and not framed)

    for _ in range(limit):
        w = word(pc)
        if w is None or pc in seen:
            return False
        seen.add(pc)
        if not stack_step(w):
            return False
        if w == 0x03E00008:
            slot = word(pc + 4)
            return slot is not None and stack_step(slot) and net == 0
        if w >> 26 == 4 and (w >> 16) & 0x3FF == 0:  # b (beq $0, $0)
            off = w & 0xFFFF
            pc = pc + 4 + 4 * (off - 0x10000 if off & 0x8000 else off)
        elif w >> 26 == 2:  # j
            pc = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
        else:
            pc += 4
    return False


def scan(memory: retail.Retail, spans: dict[int, list[tuple[int, int, str]]]) -> list[tuple[int, int, str, int, int]]:
    """(level, address, function around it, offset into it, where held) for each routine held in a
    level's data inside a function spans (level -> sorted (start, size, name)) places there."""
    out = []
    for level in sorted(memory.levels):
        code = memory.code_parts(level)
        data = [p for p in memory.levels[level] if not p.code]

        def word(a, parts=code):
            for p in parts:
                if p.holds(a):
                    return p.word(a)
            return None

        tables: set[int] = set()
        for p in code:
            n = len(p.data) // 4
            for _jr, table in retail.RetailCode.table_scan(p.base, list(struct.unpack_from(f"<{n}I", p.data))):
                tables.add(table)
        table_words: set[int] = set()
        for t in tables:
            for k in range(1024):
                w = word(t + 4 * k, data + code)
                if w is None or word(w) is None:
                    break
                table_words.add(t + 4 * k)
        own = spans.get(level, [])
        found: dict[int, tuple] = {}
        for p in data:
            n = len(p.data) // 4
            for k, w in enumerate(struct.unpack_from(f"<{n}I", p.data)):
                if w & 3 or w in found or p.base + 4 * k in table_words:
                    continue
                i = bisect.bisect_right(own, (w, 1 << 40, "")) - 1
                if i < 0 or not own[i][0] < w < own[i][0] + own[i][1]:
                    continue
                if entry_frame(word, w):
                    found[w] = (level, w, own[i][2], w - own[i][0], p.base + 4 * k)
        out += [found[a] for a in sorted(found)]
    return out


def rows(found: list[tuple[int, int, str, int, int]]) -> list[list[str]]:
    """One row per routine: the copies at one offset into one catalogue function joined."""
    by: dict[tuple[str, int], list[tuple[int, int, int]]] = {}
    for level, addr, inside, off, held in found:
        by.setdefault((inside, off), []).append((level, addr, held))
    out = []
    for (inside, off), copies in by.items():
        copies.sort()
        level, addr, held = copies[0]
        out.append([f"func_L{level:02d}_{addr:08X}", ",".join(f"{lv:02d}:{a:08X}" for lv, a, _ in copies),
                    f"{inside}+0x{off:X}", f"{level:02d}:{held:08X}"])
    return sorted(out)


def read(path: Path) -> list[tuple[str, list[tuple[int, int]]]]:
    """The table's routines: (name, [(level, address), ...])."""
    out = []
    for line in path.read_text(encoding="utf-8").splitlines():
        if not line.strip() or line.startswith("#") or line.startswith("name\t"):
            continue
        cols = line.split("\t")
        out.append((cols[0], [(int(lv), int(a, 16)) for lv, a in (p.split(":") for p in cols[1].split(","))]))
    return out


def catalogue_spans(path: Path) -> dict[int, list[tuple[int, int, str]]]:
    """The level places and sizes of a level_catalogue.py table (functions.tsv)."""
    spans: dict[int, list[tuple[int, int, str]]] = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        cols = line.split("\t")
        if line.startswith("#") or len(cols) < 7 or not cols[2].isdigit():
            continue
        for place in cols[6].split(","):
            level, _, addr = place.partition(":")
            if level.isdigit():
                spans.setdefault(int(level), []).append((int(addr, 16), int(cols[2]), cols[0]))
    for v in spans.values():
        v.sort()
    return spans


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--game", type=Path, required=True)
    ap.add_argument("--exe", type=Path, required=True, help="the retail executable")
    ap.add_argument("--dump", type=Path, required=True, help="the level dumps")
    ap.add_argument("--out", type=Path, required=True)
    args = ap.parse_args(argv)
    cfg = no_c.configure(args.game)
    low = (cfg.get("relocate") or [0x15F000])[0]
    memory = retail.Retail.from_files(args.exe, args.dump, low)
    source = args.game.parent / cfg.get("source", "")
    places = Path(cfg["places"])
    catalogue = next((p for p in (source / places, args.exe.parent.parent / places) if p.is_file()), None)
    if catalogue is None:
        print(f"table_entries: no catalogue {places}", file=sys.stderr)
        return 1
    table = rows(scan(memory, catalogue_spans(catalogue)))
    head = [f"# {cfg.get('title', cfg.get('id', ''))}: routines the game reaches through its data inside a function the catalogue joined them to.",
            "# Written by port/tools/hostgen/table_entries.py from the disc (addresses only); hostgen.json \"table_entries\".",
            "\t".join(COLUMNS)]
    args.out.write_text("\n".join(head + ["\t".join(r) for r in table]) + "\n", encoding="utf-8")
    print(f"table_entries: {len(table)} routines, {sum(r[1].count(',') + 1 for r in table)} places")
    return 0


if __name__ == "__main__":
    sys.exit(main())
