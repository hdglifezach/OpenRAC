#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 the OpenRAC contributors
"""table_entries.py: which addresses a level's data holds inside a function are routines of their own."""
from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import table_entries  # noqa: E402

JR_RA = 0x03E00008
NOP = 0


class Part:
    def __init__(self, base: int, words: list[int], code: bool):
        self.base, self.code = base, code
        self.data = b"".join(w.to_bytes(4, "little") for w in words)

    def holds(self, addr: int, size: int = 4) -> bool:
        return self.base <= addr and addr + size <= self.base + len(self.data)

    def word(self, addr: int) -> int:
        return int.from_bytes(self.data[addr - self.base:addr - self.base + 4], "little")


def words_at(base: int, words: list[int]):
    return lambda a: words[(a - base) // 4] if base <= a < base + 4 * len(words) and a % 4 == 0 else None


# Level 2's func_L02_003ED688 (0x18 bytes): two dead words, then the routine a table holds at
# 0x003ED690 (lhu $v0, 0x34($a0); andi $v0, $v0, 0xFFFD; jr $ra; sh $v0, 0x34($a0)).
CATACROM = [0x27BD0040, NOP, 0x94820034, 0x3042FFFD, JR_RA, 0xA4820034]
# A case of a switch inside a framed function: it restores the frame it never set up.
CASE = [0x8FBF0010, JR_RA, 0x27BD0020]
# A framed routine: addiu $sp, -0x20; sw $ra, 0x10($sp); lw $ra, 0x10($sp); jr $ra; addiu $sp, 0x20.
FRAMED = [0x27BDFFE0, 0xAFBF0010, 0x8FBF0010, JR_RA, 0x27BD0020]


class EntryFrame(unittest.TestCase):
    def test_a_leaf_behind_dead_words_is_a_routine(self):
        self.assertTrue(table_entries.entry_frame(words_at(0x003ED688, CATACROM), 0x003ED690))

    def test_a_label_in_its_functions_frame_is_not(self):
        self.assertFalse(table_entries.entry_frame(words_at(0x1000, CASE), 0x1000))
        # Its first word: the dead stack restore behind the Catacrom routine.
        self.assertFalse(table_entries.entry_frame(words_at(0x003ED688, CATACROM), 0x003ED688))

    def test_a_routine_with_its_own_frame_is_one(self):
        self.assertTrue(table_entries.entry_frame(words_at(0x2000, FRAMED), 0x2000))
        self.assertFalse(table_entries.entry_frame(words_at(0x2000, FRAMED), 0x2004))

    def test_code_that_runs_off_its_program_is_not(self):
        self.assertFalse(table_entries.entry_frame(words_at(0x3000, [NOP, NOP]), 0x3000))


class Scan(unittest.TestCase):
    def test_the_data_word_inside_a_function_becomes_a_row_and_copies_join(self):
        code2 = Part(0x003ED688, CATACROM, True)
        # Level 2's table holds the routine, its function's start, a number, and a label inside a
        # framed function (left out).
        framed2 = Part(0x00002000, FRAMED, True)
        data2 = Part(0x00220DA0, [0x003ED688, 0x12345678, 0, 0x003ED690, 0x00002004], False)
        code3 = Part(0x00400008, CATACROM, True)
        data3 = Part(0x00230000, [0x00400010], False)
        memory = SimpleNamespace(levels={2: [code2, framed2, data2], 3: [code3, data3]},
                                 code_parts=lambda level: [p for p in memory.levels[level] if p.code])
        spans = {2: [(0x00002000, 0x14, "func_L02_00002000"), (0x003ED688, 0x18, "func_L02_003ED688")], 3: [(0x00400008, 0x18, "func_L02_003ED688")]}
        found = table_entries.scan(memory, spans)
        self.assertEqual(found, [(2, 0x003ED690, "func_L02_003ED688", 8, 0x00220DAC),
                                 (3, 0x00400010, "func_L02_003ED688", 8, 0x00230000)])
        rows = table_entries.rows(found)
        self.assertEqual(rows, [["func_L02_003ED690", "02:003ED690,03:00400010", "func_L02_003ED688+0x8", "02:00220DAC"]])
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "table_entries.tsv"
            path.write_text("# head\n" + "\t".join(table_entries.COLUMNS) + "\n" + "\t".join(rows[0]) + "\n")
            self.assertEqual(table_entries.read(path), [("func_L02_003ED690", [(2, 0x003ED690), (3, 0x00400010)])])


if __name__ == "__main__":
    unittest.main()
