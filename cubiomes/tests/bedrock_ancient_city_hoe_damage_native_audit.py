"""Audit the 1.19.0.5 set_damage RNG and arithmetic instruction path."""
import struct
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
pe = probe.NativePE(Path(sys.argv[1]))


def at(address, expected):
    actual=pe.data[pe.offset(address):pe.offset(address)+len(expected)]
    if actual!=expected:
        raise AssertionError(f"instruction changed at RVA {address:#x}")


assert pe.data[pe.offset(0x381d9d8):pe.offset(0x381d9d8)+11]==b"set_damage\0"
at(0xc38fd,bytes.fromhex("48 8d 15 d4 a0 75 03"))
at(0xc3929,bytes.fromhex("48 8d 05 68 15 e8 03"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f44e98+16))[0]-pe.base==0x27732f0
at(0x2773316,bytes.fromhex("e8 05 00 02 00"))
at(0x27933d0,bytes.fromhex("48 8d 05 79 28 7b 01"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f45c50+16))[0]-pe.base==0x27931d0
# Damageable item branch draws from the supplied loot RNG, converts to a
# float, interpolates the configured range, subtracts from 1, multiplies by
# the item's max-damage virtual result and floors the result.
at(0x27931fd,bytes.fromhex("ff 90 80 00 00 00 84 c0"))
at(0x279321e,bytes.fromhex("e8 ad 29 a1 fd"))
at(0x2793245,bytes.fromhex("66 0f 5a c8 f3 0f 59 ca f3 0f 58 cb f3 0f 5c f1"))
at(0x2793268,bytes.fromhex("ff 90 78 01 00 00"))
at(0x279327e,bytes.fromhex("f3 0f 59 ce"))
at(0x2793287,bytes.fromhex("f3 0f 2c c1"))
at(0x2793295,bytes.fromhex("0f 2f c1 0f 46 d0"))
assert struct.unpack_from("<f",pe.data,pe.offset(0x385f20c))[0]==1.0
print("1.19.0.5 set_damage instruction audit passed")
