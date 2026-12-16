"""Audit 1.19.0.5 random-enchant RNG boundary without executing the game."""
import struct
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
pe = probe.NativePE(Path(sys.argv[1]))


def at(address, expected):
    actual = pe.data[pe.offset(address):pe.offset(address)+len(expected)]
    if actual != expected:
        raise AssertionError(f"instruction changed at RVA {address:#x}")


assert pe.data[pe.offset(0x381da18):pe.offset(0x381da18)+17] == b"enchant_randomly\0"
at(0xc3b44,bytes.fromhex("48 8d 3d cd 9e 75 03"))
at(0xc3b8c,bytes.fromhex("48 8d 05 45 12 e8 03"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f44dd8+0x10))[0]-pe.base==0x2773170
at(0x2773196,bytes.fromhex("e8 55 a8 ff ff"))
at(0x276da91,bytes.fromhex("e8 2a fe ff ff"))
at(0x276d8fa,bytes.fromhex("48 8d 05 bf 76 7d 01"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f44fc0+0x10))[0]-pe.base==0x276d9b0
# One MT word from loot RNG, modulo 30, then item-enchant helper.
at(0x276d9bc,bytes.fromhex("49 8d 48 20 e8 0b 82 a3 fd"))
at(0x276d9ca,bytes.fromhex("b8 89 88 88 88 45 8b c2 f7 e1 c1 ea 04 6b c2 1e 2b c8"))
at(0x276d9e5,bytes.fromhex("e9 e6 4e fb ff"))
# The common enchantment generator fetches an independent thread-local RNG.
at(0x27230fd,bytes.fromhex("e8 4e b0 d3 fd"))
at(0x45e15a,bytes.fromhex("65 48 8b 04 25 58 00 00 00"))
print("1.19.0.5 random-book enchant RNG boundary audit passed")
