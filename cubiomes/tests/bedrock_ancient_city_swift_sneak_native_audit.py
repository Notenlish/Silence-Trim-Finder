"""Check 1.19.0.5 specific-enchant level draw and Swift Sneak registration."""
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

# Loader registers specific_enchants and constructs its concrete function.
at(0xc4264, bytes.fromhex("48 8d 3d bd 98 75 03"))
assert pe.data[pe.offset(0x381db28):pe.offset(0x381db28)+18] == b"specific_enchants\0"
at(0xc42ac, bytes.fromhex("48 8d 05 e5 08 e8 03"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f44b98)+16)[0]-pe.base == 0x2772cf0
at(0x2772d16, bytes.fromhex("e8 65 42 02 00"))
at(0x2797092, bytes.fromhex("48 8d 05 c7 ea 7a 01"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f45b60)+16)[0]-pe.base == 0x2796c80
at(0x2796c89, bytes.fromhex("e8 82 fe ff ff"))
# The function forms an inclusive interval and draws modulo its width from
# the supplied loot RNG. The table supplies [1,3].
at(0x2796b80, bytes.fromhex("44 8b 53 08 8b 7b 04 41 ff c2 41 3b fa 7d 1c"))
at(0x2796b98, bytes.fromhex("49 8d 4f 20 e8 2f f0 a0 fd 33 d2 41 f7 f2"))
# Registry constructs the Swift Sneak object at slot 37, then stores it.
at(0x2721812, bytes.fromhex("c6 85 f0 06 00 00 25"))
at(0x272183a, bytes.fromhex("e8 c1 9a 00 00"))
assert pe.data[pe.offset(0x3818cf0):pe.offset(0x3818cf0)+12] == b"swift_sneak\0"
# Conversion helper uses the global string initialized to minecraft:enchanted_book.
at(0x93614, bytes.fromhex("4c 8d 0d bd 82 76 03"))
at(0x93620, bytes.fromhex("48 8d 0d d1 a0 c8 03"))
assert pe.data[pe.offset(0x37fb8d8):pe.offset(0x37fb8d8)+25] == b"minecraft:enchanted_book\0"
at(0x2725c7c, bytes.fromhex("48 8d 05 75 7a 5f 01"))
# The specific-enchantment apply path calls the item-enchantment routine,
# which invokes the conversion helper only after a successful application.
at(0x2796c1d, bytes.fromhex("e8 3e bd f8 ff"))
at(0x27229b1, bytes.fromhex("e8 7a 32 00 00"))
print("1.19.0.5 Swift Sneak level-draw audit passed")
