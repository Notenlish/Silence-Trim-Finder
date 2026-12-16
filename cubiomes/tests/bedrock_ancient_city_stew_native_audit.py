"""Audit the 1.19.0.5 ice-box stew effect selector without running the PE."""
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

def ptr(address):
    return struct.unpack_from("<Q",pe.data,pe.offset(address))[0]-pe.base

at(0xc44e3, bytes.fromhex("48 8d 0d 9e 96 75 03"))
assert pe.data[pe.offset(0x381db88):pe.offset(0x381db88)+16] == b"set_stew_effect\0"
at(0xc450c, bytes.fromhex("48 8d 05 f5 05 e8 03"))
assert ptr(0x3f44b08+16)==0x2772b70
at(0x2772b96, bytes.fromhex("e8 25 52 0a 00"))
at(0x281791a, bytes.fromhex("48 8d 05 3f f4 73 01"))
assert ptr(0x3f56d60+32)==0x28179b0
assert ptr(0x3f56d60+16)==0x2817bc0
# The normal block-entity loot fill loads the saved seed at +0xe8 and passes
# its non-null source object (dereferenced on entry) to the loot dispatcher.
# The dispatcher puts that object at +8 of the context passed to table fill.
at(0x2577390,bytes.fromhex("48 89 5c 24 10"))
at(0x25774db,bytes.fromhex("89 9f e8 00 00 00"))
at(0x2577678,bytes.fromhex("48 8b 02 48 8b ca ff 90 60 09 00 00"))
at(0x2577710,bytes.fromhex("8b 85 e8 00 00 00"))
at(0x257773d,bytes.fromhex("49 8b d6 48 8b ce e8 58 c8 31 ff"))
at(0x1893fd0,bytes.fromhex("48 8b f1"))
at(0x18940ce,bytes.fromhex("c7 45 a0 00 00 00 00 48 89 75 a8"))
at(0x189412b,bytes.fromhex("4c 8d 4d a0 4d 8b c4 49 8b d7 49 8b ce e8 03 67 ed 00"))
at(0x276a871,bytes.fromhex("e8 fa fe ff ff"))
at(0x276a78e,bytes.fromhex("49 8b e9"))
at(0x276a7f0,bytes.fromhex("4c 8b cd 4d 8b c6 48 8b d7 48 8b 0b e8 3f f1 ff ff"))
at(0x2769940,bytes.fromhex("48 89 6c 24 18"))
at(0x2769966,bytes.fromhex("4d 8b f9"))
at(0x2769af0,bytes.fromhex("4d 8b cf 4c 8b c7 49 8b d4 48 8b ce e8 1f fc ff ff"))
# A null context field skips the effect. For a suspicious stew, the supplied
# RNG's bounded-integer vtable call chooses an element of the configured list.
at(0x28179cc, bytes.fromhex("49 83 79 08 00 0f 84 ad 01 00 00"))
at(0x28179ee, bytes.fromhex("48 8d 1d f3 4b 50 01"))
at(0x96164, bytes.fromhex("4c 8d 0d d5 75 76 03"))
at(0x96170, bytes.fromhex("48 8d 0d 71 64 c8 03"))
assert pe.data[pe.offset(0x37fd740):pe.offset(0x37fd740)+26] == b"minecraft:suspicious_stew\0"
at(0x2817a30, bytes.fromhex("49 8b 06 4c 8b 40 08 48 8b 56 28 48 2b 56 20 48 c1 fa 02 49 8b ce 41 ff d0"))
at(0x2817a4d, bytes.fromhex("48 63 c8 48 8b 46 20 44 8b 0c 88"))
# The other apply overload also checks the context pointer and draws from the
# supplied MT state, with modulo equal to the configured effect-list length.
at(0x2817be0, bytes.fromhex("49 83 79 08 00 0f 84 87 01 00 00"))
at(0x2817c5c, bytes.fromhex("49 8d 4c 24 20"))
at(0x2817c66, bytes.fromhex("e8 65 df 98 fd 33 d2 41 f7 f2"))
print("1.19.0.5 ice-box stew effect selection audit passed")
