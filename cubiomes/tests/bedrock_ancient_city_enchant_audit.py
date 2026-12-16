"""Audit selected native 1.19.0.5 enchant-RNG call sites, without executing PE.

Usage: python tests/bedrock_ancient_city_enchant_audit.py path/to/Minecraft.Windows.exe
Offsets and the digest apply only to the user's installed 1.19.0.5 executable.
"""
import struct
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
pe = probe.NativePE(Path(sys.argv[1]))

def at(rva, expected):
    actual = pe.data[pe.offset(rva):pe.offset(rva) + len(expected)]
    if actual != expected:
        raise AssertionError(f"bytes differ at RVA {rva:#x}")

def call(source, target):
    offset = pe.offset(source)
    raw = pe.data[offset:offset+5]
    if raw[0] != 0xe8 or source + 5 + int.from_bytes(raw[1:], 'little', signed=True) != target:
        raise AssertionError(f"call differs at RVA {source:#x}")

# Loader constructs the enchant-with-levels function with this vtable.
at(0x276dc2c, bytes.fromhex('48 8d 05 b5 73 7d 01'))
at(0x276dac0, bytes.fromhex('48 89 5c 24 08'))
call(0x276dad8, 0x276b780)  # level range from supplied loot RNG
at(0x276daf3, bytes.fromhex('e9 d8 4d fb ff'))  # tailcall to item enchanting
call(0x272290a, 0x2722f90)  # create enchantments
call(0x27230fd, 0x45e150)   # fetch independent RNG
at(0x45e15a, bytes.fromhex('65 48 8b 04 25 58 00 00 00'))  # Windows TLS
call(0x2723140, 0x1a5bd0)   # consume that RNG's MT state

# The lazy per-thread object is initialized through the TLS object's vtable
# slot +0x10. That slot reaches constructor 0x46a190, which seeds an
# std::mt19937 at object+0x20 from std::random_device. Enchantment results are
# therefore independent of the world/loot seed and not deterministic.
at(0x64ea0, bytes.fromhex(
    '65 48 8b 04 25 58 00 00 00 ba 70 01 00 00 48 8b 08 33 c0 '
    '48 89 44 0a 10 48 89 44 0a 18 48 89 44 0a 20 48 89 44 0a 28 '
    '48 89 44 0a 30 48 89 44 0a 38 48 89 44 0a 40 48 89 04 0a '
    '48 8d 42 08 48 03 c1 48 8d 0d 38 de db 03 48 89 08 '
    '48 8d 0d be e2 4a 03 48 89 40 38 e9 65 ac 1f 03'))
at(0x45e173, bytes.fromhex('e8 78 fa c7 ff'))
at(0x45e19e, bytes.fromhex('48 8b 01 48 8d 54 24 30 ff 50 10'))
vtable_slot = struct.unpack_from('<Q', pe.data, pe.offset(0x3e22d20 + 0x10))[0] - pe.base
assert vtable_slot == 0x18e9740
at(0x18e9740, bytes.fromhex('48 8b 0a e9 48 0a b8 fe'))
at(0x46a1d4, bytes.fromhex('ff 15 76 76 0f 03'))  # call _Random_device IAT
assert 0x46a1da + struct.unpack_from('<i', pe.data, pe.offset(0x46a1d4) + 2)[0] == 0x3561850
call(0x46a1f0, 0x1a5b30)
at(0x1a5b30, bytes.fromhex(
    '33 c0 89 51 08 c6 81 d0 09 00 00 00 4c 8d 49 10 89 81 d4 09 00 00 '
    '41 ba 8d 01 00 00 88 81 d8 09 00 00 44 8d 40 01 48 89 81 e0 09 00 00 '
    '89 51 0c 8b c2 4d 8d 49 04 c1 e8 1e 33 c2 69 d0 65 89 07 6c'))
# Resolve the import name instead of trusting the fixed IAT address alone.
pe_off = struct.unpack_from('<I', pe.data, 0x3c)[0]
optional = pe_off + 24
import_rva, _ = struct.unpack_from('<II', pe.data, optional + 112 + 8)
target_iat = 0x3561850
found = None
off = pe.offset(import_rva)
while True:
    ilt, _, _, name_rva, iat = struct.unpack_from('<IIIII', pe.data, off)
    if not name_rva:
        break
    name_off = pe.offset(name_rva)
    dll = pe.data[name_off:pe.data.index(b'\0', name_off)].decode()
    table = pe.offset(ilt if ilt else iat)
    index = 0
    while True:
        value = struct.unpack_from('<Q', pe.data, table + 8 * index)[0]
        if not value:
            break
        if iat + 8 * index == target_iat:
            assert not (value & (1 << 63))
            name_off = pe.offset(value + 2)
            found = (dll, pe.data[name_off:pe.data.index(b'\0', name_off)].decode())
        index += 1
    off += 20
assert found == ('MSVCP140_APP.dll', '?_Random_device@std@@YAIXZ'), found
print('1.19.0.5 enchant RNG call-site audit passed (std::random_device seeds TLS MT)')
