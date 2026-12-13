import math
import struct
import unittest

import lighting as L


def f(x: float) -> int:
    return struct.unpack("<I", struct.pack("<f", x))[0]


def table() -> list[tuple[int, int]]:
    t = [(f(math.cos(i * math.tau / 256)), f(math.sin(i * math.tau / 256))) for i in range(256)]
    t[0], t[64], t[192] = (f(1.0), 0), (0, f(1.0)), (0, f(-1.0))
    return t


class Ps2Float(unittest.TestCase):
    # The checks ReRAC's tfrag_light.rs makes of its float model.
    def test_truncates(self):
        self.assertEqual(L.add(f(65536.0), f(0.5 / 128.0 * 1.999)), f(65536.0))
        self.assertEqual(L.add(f(65536.0), f(1.0)), f(65537.0))
        self.assertEqual(L.mul(f(1.0), f(0.3)), f(0.3))
        self.assertEqual(L.mul(0x3F800003, 0x3FC00001), 0x3FC00005)
        self.assertEqual(L.add(f(1.0), f(-1.0)), 0)
        self.assertEqual(L.add(f(1.0), f(1e-10)), f(1.0))
        self.assertEqual(L.add(f(1.0), f(-1.5 * 2.0 ** -24)), 0x3F7FFFFF)
        self.assertEqual(L.sqrt(f(4.0)), f(2.0))
        self.assertEqual(L.sqrt(f(2.0)), 0x3FB504F3)
        self.assertEqual(L.div(f(1.0), f(4.0)), f(0.25))
        self.assertEqual(L.div(f(1.0), f(3.0)), 0x3EAAAAAA)
        self.assertEqual(L.itof12(0x800), f(0.5))
        self.assertEqual(L.itof12(-4096 * 3), f(-3.0))
        self.assertEqual(L.mul(f(1e30), f(1e30)), L.MAX)


class Vertex(unittest.TestCase):
    def bank(self, colour_a, dir_a, back=0.0):
        bank = [[[0] * 4 for _ in range(4)] for _ in range(L.BANK_SETS)]
        bank[0] = [L.bits((*colour_a, back)), L.bits((*dir_a, 0.0)), [0] * 4, [0] * 4]
        return bank

    def test_base_colour_only(self):
        bank = [[[0] * 4 for _ in range(4)] for _ in range(L.BANK_SETS)]
        # 5:5:5:1 (8, 16, 24) with the alpha bit: bytes (64, 128, 192, 128).
        colour = 8 | 16 << 5 | 24 << 10 | 1 << 15
        self.assertEqual(L.light_vertex(bank, L.decode_normal(table(), 0, 64), colour, 0), (64, 128, 192, 128))

    def test_sun_from_above_lights_an_upward_normal(self):
        # Elevation 64: N = (0, 0, 1), n = -N; a sun travelling down (0, 0, -1) gives d = 1.
        bank = self.bank((0.5, 0.25, 1.0), (0.0, 0.0, -1.0))
        n = L.decode_normal(table(), 0, 64)
        self.assertEqual(L.light_vertex(bank, n, 0, 0), (64, 32, 128, 0))
        # Facing away: the back factor 0 leaves only the base.
        self.assertEqual(L.light_vertex(bank, L.decode_normal(table(), 0, 192), 0, 0), (0, 0, 0, 0))

    def test_clamped_at_255(self):
        bank = self.bank((4.0, 4.0, 4.0), (0.0, 0.0, -1.0))
        self.assertEqual(L.light_vertex(bank, L.decode_normal(table(), 0, 64), 0x7FFF, 0)[:3], (255, 255, 255))

    def test_deadlocked_tfrag_shadow_scale(self):
        # LightTfrags 0x004E4654: byte 1 of each 8-byte record scales lit RGB by scale >> 7,
        # and floors alpha at 0x80.
        bank = [[[0] * 4 for _ in range(4)] for _ in range(L.BANK_SETS)]
        colour = 10 | 20 << 5 | 30 << 10 | 1 << 15  # (80, 160, 240, 128)
        recs = struct.pack("<HBBHH", 64 << 8, 0, 64, colour, 0) + struct.pack("<HBBHH", 96 << 8, 0, 64, colour, 0)
        self.assertEqual(L.light_records(recs, -1, bank, table(), shadow_scale=False),
                         [(80, 160, 240, 128), (80, 160, 240, 128)])
        self.assertEqual(L.light_records(recs, -1, bank, table(), shadow_scale=True),
                         [(40, 80, 120, 128), (60, 120, 180, 128)])

    def test_legacy_tie_records_have_no_header(self):
        import gc_tie_colours as G
        cls = bytearray(0x60)
        struct.pack_into("<IH", cls, 0x34, 0x50, 2)
        struct.pack_into("<f", cls, 0x40, 2.5)
        struct.pack_into("<3hH", cls, 0x50, -1, 23, 321, 0x4000)
        self.assertEqual(G.slot_positions(cls)[:3], [-1, 23, 321])
        self.assertEqual(G.class_scale(cls), 2.5)
        self.assertEqual(G.slot_normal_codes(cls), [0x4000, 0])
        self.assertIsNone(G.slot_scales(cls))

    def test_deadlocked_tie_header_and_shadow_scale(self):
        import gc_tie_colours as G
        # Build a synthetic Deadlocked tie class blob with the 16-byte 0xDEAD header at +0x34.
        cls = bytearray(0x80)
        struct.pack_into("<I", cls, 0x34, 0x50)
        struct.pack_into("<H", cls, 0x38, 2)
        struct.pack_into("<4I", cls, 0x50, 0x3F800000, 1, 0xDEAD, 0xDEAD)
        # Two 8-byte slot records at 0x60: signed XYZ bytes, byte 5 = scale, u16 +6 = normal code.
        struct.pack_into("<3b2BBH", cls, 0x60, -2, 1, 3, 0, 0, 64, 0x4000)
        struct.pack_into("<5BBH", cls, 0x68, 0, 0, 0, 0, 0, 96, 0x4000)
        self.assertEqual(G.slot_normal_codes(bytes(cls)), [0x4000, 0x4000])
        self.assertEqual(G.slot_scales(bytes(cls)), [64, 96])
        self.assertEqual(G.slot_positions(cls), [-512, 256, 768, 0, 0, 0])
        self.assertEqual(G.class_scale(cls), 1.0)
        zero_set = [[0.0, 0.0, 0.0, 0.0], [0.0, 0.0, -1.0, 0.0], [0.0, 0.0, 0.0, 0.0], [0.0, 0.0, 1.0, 0.0]]
        identity = [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1]
        lit = G.light_slots([(80, 160, 240, 128), (80, 160, 240, 128)], bytes(cls), identity, zero_set)
        self.assertEqual(lit, [(40, 80, 120, 128), (60, 120, 180, 128)])
        # With header flag bit 0 cleared, scales are not applied.
        struct.pack_into("<I", cls, 0x54, 0)
        self.assertIsNone(G.slot_scales(bytes(cls)))
        self.assertEqual(G.slot_positions(cls)[:3], [-512, 256, 768])
        lit_off = G.light_slots([(80, 160, 240, 128), (80, 160, 240, 128)], bytes(cls), identity, zero_set)
        self.assertEqual(lit_off, [(80, 160, 240, 128), (80, 160, 240, 128)])



class NormalTable(unittest.TestCase):
    def test_read_where_the_version_keeps_it(self):
        # A synthetic ELF: one load segment at 0x1000 from file offset 0x100, the table at 0x1200.
        exe = bytearray(0x100 + 0x1000)
        struct.pack_into("<I", exe, 0x1C, 0x34)
        struct.pack_into("<HH", exe, 0x2A, 0x20, 1)
        struct.pack_into("<5I", exe, 0x34, 1, 0x100, 0x1000, 0x1000, 0x1000)
        words = [w for pair in table() for w in pair]
        struct.pack_into("<512I", exe, 0x300, *words)
        self.assertEqual(L.normal_table(bytes(exe), 0x1200), table())
        with self.assertRaises(L.FormatError):
            L.normal_table(bytes(exe))      # SCES_509.16's address is outside this one
        with self.assertRaises(L.FormatError):
            L.normal_table(bytes(exe), 0x1C00)  # runs past the segment

    def test_found_in_a_level_program(self):
        # Up Your Arsenal: each level's program carries the table; its start is searched for and
        # every pair checked to be a unit vector.
        words = [w for pair in table() for w in pair]
        program = bytearray(0x40) + struct.pack("<512I", *words) + bytearray(0x10)
        self.assertEqual(L.program_normal_table(bytes(program)), table())
        broken = bytearray(program)
        struct.pack_into("<I", broken, 0x40 + 8 * 100, f(0.5))  # pair 100 no longer a unit vector
        self.assertIsNone(L.program_normal_table(bytes(broken)))
        self.assertIsNone(L.program_normal_table(b""))


if __name__ == "__main__":
    unittest.main()
