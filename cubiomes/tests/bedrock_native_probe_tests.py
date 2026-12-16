"""Synthetic unwind-chain regressions; no game executable is needed."""
import struct
import unittest

from bedrock_native_probe import NativePE
from bedrock_biome_height_assets_probe import load_jsonc


class UnwindTests(unittest.TestCase):
    def setUp(self):
        self.pe = NativePE.__new__(NativePE)
        self.pe.data = bytearray(512)
        self.pe.sections = [(".xdata", 0, 512, 0, 512)]
        self.pe.data[16] = 1  # version one, no chain

    def chain(self, at, parent, slots=0):
        self.pe.data[at:at + 4] = bytes([1 | (4 << 3), 0, slots, 0])
        struct.pack_into("<III", self.pe.data, at + 4 + 2 * ((slots + 1) & ~1), *parent)

    def test_contiguous_chain_and_alignment(self):
        parent = (0x1000, 0x1015, 16)
        child = (0x1015, 0x1080, 32)
        tail = (0x1080, 0x1090, 80)
        self.chain(32, parent, slots=3)
        self.chain(80, child)
        self.assertEqual(self.pe.unwind_ranges([tail, child, parent]), [(0x1000, 0x1090)])

    def test_shared_unwind_is_not_shared_ownership(self):
        entries = [(0x1000, 0x1010, 16), (0x1010, 0x1020, 16)]
        self.assertEqual(self.pe.unwind_ranges(entries), [e[:2] for e in entries])

    def test_cold_fragment_does_not_swallow_unrelated_code(self):
        parent = (0x1000, 0x1010, 16)
        child = (0x2000, 0x2010, 32)
        unrelated = (0x1500, 0x1510, 16)
        self.chain(32, parent)
        self.assertEqual(self.pe.unwind_ranges([parent, child, unrelated]),
                         [(0x1000, 0x1010), (0x1500, 0x1510), (0x2000, 0x2010)])

    def test_cycle_rejected(self):
        entry = (0x1000, 0x1010, 32)
        self.chain(32, entry)
        with self.assertRaisesRegex(ValueError, "cyclic"):
            self.pe.unwind_ranges([entry])


class XrefTests(unittest.TestCase):
    def probe(self, code):
        pe = NativePE.__new__(NativePE)
        pe.data = code
        pe.sections = [(".text", 0x1000, len(code), 0, len(code))]
        return pe

    def test_call_inside_prior_candidate_displacement(self):
        code = bytearray(12)
        code[0] = code[2] = 0xe8
        struct.pack_into('<i', code, 3, 0x2000-(0x1002+5))
        self.assertEqual(list(self.probe(code).xrefs(0x2000, calls=True)), [0x1002])

    def test_lea_inside_prior_candidate_displacement(self):
        code = bytearray(16)
        code[0:3] = b'\x48\x8d\x05'
        code[4:7] = b'\x48\x8d\x0d'
        struct.pack_into('<i', code, 7, 0x2000-(0x1004+7))
        self.assertEqual(list(self.probe(code).xrefs(0x2000)), [0x1004])


class AssetJsonTests(unittest.TestCase):
    def test_comments_trailing_commas_and_strings(self):
        self.assertEqual(load_jsonc(
            b'{"url":"https://x/*keep*/",/*gone*/"v":[1,2,],//gone\n}'),
            {'url':'https://x/*keep*/','v':[1,2]})

    def test_bom_and_escaped_quote(self):
        self.assertEqual(load_jsonc(b'\xef\xbb\xbf{"v":"a\\\"//b",}'),
                         {'v':'a"//b'})


if __name__ == "__main__":
    unittest.main()
