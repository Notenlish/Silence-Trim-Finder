"""Audit native 1.19.0.5 set_data range-helper call sites, without running PE."""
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

assert pe.data[pe.offset(0x381d9e8):pe.offset(0x381d9e8)+9] == b"set_data\0"
at(0xc3895, bytes.fromhex("48 8d 15 4c a1 75 03"))
at(0xc38ba, bytes.fromhex("48 8d 05 a7 15 e8 03"))
assert ptr(0x3f44e68+16)==0x2772ff0
at(0x2773016, bytes.fromhex("e8 95 19 02 00"))
at(0x2794b63, bytes.fromhex("48 8d 05 0e 11 7b 01"))
assert ptr(0x3f45c78+16)==0x2793ec0
assert ptr(0x3f45c78+32)==0x2793420
for address, encoded in [(0x27934d5,"e8 a6 82 fd ff"),
                         (0x27937f0,"e8 8b 7f fd ff"),
                         (0x2793f7b,"e8 00 78 fd ff")]:
    at(address,bytes.fromhex(encoded))
# The helper turns an integral inclusive range [n,n] into width 1; on this
# path it still calls the supplied RNG before reducing modulo that width.
at(0x276b7b4,bytes.fromhex("41 ff c2 45 3b da 7c 08 41 8b c3 48 83 c4 28 c3 45 2b d3 75 0b"))
at(0x276b7d4,bytes.fromhex("48 8d 4a 20 e8 f3 a3 a3 fd 33 d2 41 f7 f2"))
print("1.19.0.5 set_data range-helper call-site audit passed")
