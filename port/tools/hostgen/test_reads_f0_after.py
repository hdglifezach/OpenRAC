# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 the OpenRAC contributors
"""Tests for asmc.Translator._reads_f0_after: whether a call through a code address keeps its float result.

    python3 -m unittest port/tools/hostgen/test_reads_f0_after.py

Deadlocked's func_L01_0056DF50 calls a moby class's float getter through a code address, branches to its
epilogue and returns $f0. The walk stopped at the branch, so the call was translated as an int call, the
getter's $f0 was dropped and the function returned 0.0: Valix's Power Up! orb markers never saw a hack
progress of 1.0 and the challenge never completed.
"""
from __future__ import annotations

import sys
import types
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import asm  # noqa: E402
import asmc  # noqa: E402
import ctype  # noqa: E402


def code(ret: str, *, tail: list[asm.Insn] | None = None):
    insns = [
        asm.Insn("jalr", 0x100, 0, rs=2, rd=31),         # the call through a code address
        asm.Insn("sll", 0x104, 0),                        # delay slot (nop)
        asm.Insn("beq", 0x108, 0, rs=0, rt=0, target=0x200),
        asm.Insn("ld", 0x10C, 0, rs=29, rt=16),           # delay slot
        asm.Insn("ld", 0x200, 0, rs=29, rt=31),
        asm.Insn("jr", 0x204, 0, rs=31),
        asm.Insn("addiu", 0x208, 0, rs=29, rt=29, imm=16),
    ] + (tail or [])
    by = {i.addr: i for i in insns}
    return types.SimpleNamespace(
        at=by.get,
        reach=set(by),
        sig=types.SimpleNamespace(ret=ctype.Base(ret), params=[]),
        program=types.SimpleNamespace(typedefs={}),
    )


class ReadsF0AfterTest(unittest.TestCase):
    def reads(self, t) -> bool:
        return asmc.Translator._reads_f0_after(t, 0x100)

    def test_a_branch_to_the_epilogue_of_a_float_function_reads_f0(self):
        self.assertTrue(self.reads(code("float")))

    def test_a_branch_to_the_epilogue_of_an_int_function_does_not(self):
        self.assertFalse(self.reads(code("int")))

    def test_f0_written_before_the_return_is_not_the_calls_result(self):
        t = code("float")
        mtc1 = asm.Insn("mtc1", 0x200, 0, rt=0, fs=0)  # $f0 = 0 at the epilogue
        insns = {a: t.at(a) for a in t.reach}
        insns[0x200] = mtc1
        t.at = insns.get
        self.assertFalse(self.reads(t))


if __name__ == "__main__":
    unittest.main()
