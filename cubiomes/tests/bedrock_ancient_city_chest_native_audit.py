"""Check the 1.19.0.5 template chest-seeding instruction path without executing it."""
import sys
import struct
import subprocess
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
pe = probe.NativePE(Path(sys.argv[1]))

def at(address, expected):
    actual = pe.data[pe.offset(address):pe.offset(address)+len(expected)]
    if actual != expected:
        raise AssertionError(f"instruction changed at RVA {address:#x}")

# The fifth argument is saved for use as the external RNG.
at(0x2514c4f, bytes.fromhex("48 8b 85 c0 0b 00 00 48 89 45 98"))
# Block entity type 2 enters the LootTableSeed check.
at(0x25157e0, bytes.fromhex("83 f8 02 0f 85 b5 00 00 00"))
at(0x25157ec, bytes.fromhex("48 8d 0d 35 93 25 01"))
assert pe.data[pe.offset(0x376eb28):pe.offset(0x376eb28)+14] == b"LootTableSeed\0"
# An existing tag bypasses the external RNG draw; absent tags call slot 0x10.
at(0x2515833, bytes.fromhex("e8 e8 49 f6 fe 84 c0 75 62"))
at(0x251583c, bytes.fromhex("48 8b 4d 98 48 8b 01 ff 50 10"))
# The returned integer is passed to the tag insertion helper.
at(0x251588c, bytes.fromhex("44 8b c0 48 8d 95 a0 00 00 00 49 8b ce"))
at(0x2515899, bytes.fromhex("e8 32 43 f6 fe"))
# The external RNG is saved in this stack slot and the main unwind range has
# exactly one subsequent direct load from that slot: the conditional seed
# assignment above. This is a static direct-use check, not a proof of all
# indirect calls or omitted cold/unwind fragments.
assert pe.function(0x2514c00)==(0x2514c00,0x2515bbe)
disassembly=subprocess.check_output(["objdump","-d",
    "--start-address=0x142514c00","--stop-address=0x142515bbe",str(pe.path)],text=True)
slot_uses=[line.strip() for line in disassembly.splitlines() if "-0x68(%rbp)" in line]
assert len(slot_uses)==2 and slot_uses[0].startswith("142514c56:") and slot_uses[1].startswith("14251583c:"),slot_uses
# Structure population initializes one RNG from the low 32 bits returned by
# an object getter, draws two values via RNG vtable +0x10, makes each odd,
# combines them with two supplied chunk coordinates, XORs the same getter's
# low word, and reseeds that RNG. These instructions match the independently
# traced 1.18 structure population calculation. Getter identity, exact inputs,
# and the path from this caller to every city chest remain separate questions.
at(0x2963d76,bytes.fromhex("4c 8d 7e 20 49 8b 4c 24 10 48 8b 01 ff 90 68 03 00 00 8b d0 49 8b cf"))
at(0x2963d8d,bytes.fromhex("e8 9e 1d 84 fd"))
# The reseed target initializes a 624-word MT state with the standard
# 1812433253 recurrence; it takes the 32-bit seed in EDX.
at(0x1a5b30,bytes.fromhex("33 c0 89 51 08"))
at(0x1a5b60,bytes.fromhex("8b c2 4d 8d 49 04 c1 e8 1e 33 c2 69 d0 65 89 07 6c 41 03 d0"))
at(0x1a5b81,bytes.fromhex("c7 81 cc 09 00 00 70 02 00 00"))
# The standard random-object constructor installs a vtable whose +0x10
# returns one MT word shifted right by one, matching the model's nextInt31.
# This does not yet prove that every template caller supplies that class.
at(0x1a5704,bytes.fromhex("48 8d 05 25 b9 b8 03"))
at(0x1a5715,bytes.fromhex("48 89 01"))
at(0x1a571f,bytes.fromhex("e8 0c 04 00 00"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3d31030+0x10))[0]-pe.base==0x1a57a0
at(0x1a57a4,bytes.fromhex("e8 27 04 00 00 d1 e8"))
at(0x2963d98,bytes.fromhex("41 ff 53 10 99 2b c2 d1 f8 8d 3c 45 01 00 00 00"))
at(0x2963db1,bytes.fromhex("ff 50 10 99 2b c2 d1 f8 8d 1c 45 01 00 00 00"))
at(0x2963dcb,bytes.fromhex("ff 90 68 03 00 00 8b d3 4c 8b 5c 24 58 41 0f af 53 04 8b cf 41 0f af 0b 03 d1 33 d0 49 8b cf"))
at(0x2963dea,bytes.fromhex("e8 41 1d 84 fd"))
# A saved RandomSeed long is passed to the setter, which uses property key
# 0x3d18e60. The getter returns that property's 64-bit value and occupies slot
# +0x368 in three native vtables. The population caller uses that slot, but
# its concrete object construction is not yet traced here.
assert pe.data[pe.offset(0x37f6108):pe.offset(0x37f6108)+11] == b"RandomSeed\0"
at(0x20fc612,bytes.fromhex("e8 b9 df 37 ff"))
at(0x20fc61c,bytes.fromhex("48 8b 58 08"))
at(0x20fc638,bytes.fromhex("e8 13 1f 00 00"))
at(0x20fe56c,bytes.fromhex("4c 8d 05 ed a8 c1 01"))
at(0x2228a77,bytes.fromhex("48 8d 15 e2 03 af 01"))
at(0x2228a9a,bytes.fromhex("48 8d 15 bf 03 af 01"))
at(0x2228abb,bytes.fromhex("48 8b 00"))
for vtable in (0x3d89b48,0x3e20030,0x3ebbe40):
    slot=struct.unpack_from("<Q",pe.data,pe.offset(vtable+0x368))[0]-pe.base
    assert slot==0x2228a50
# A 1.19 generator constructor assigns a vtable whose +0x40 slot is the
# population routine. Its base constructor stores argument +0xc8 at the +0x10
# slot later dereferenced by population; argument type is not established.
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f84ec0+0x40))[0]-pe.base==0x2963360
at(0x2a8c75c,bytes.fromhex("e8 4f 56 ed ff"))
at(0x2a8c762,bytes.fromhex("48 8d 05 57 87 4f 01 48 89 07"))
at(0x2961df7,bytes.fromhex("e8 04 78 87 ff"))
at(0x21d9644,bytes.fromhex("48 8b 82 c8 00 00 00 eb 02 33 c0 48 89 41 10"))
# Population iterates the structure list, passing the same RNG object to the
# structure dispatcher; the closure forwards it to each matching start's
# virtual +8 method. No claim is made about earlier or downstream RNG draws.
at(0x2963e17,bytes.fromhex("4c 8b c6 48 8d 95 a0 01 00 00 48 8b 0b e8 f7 97 bb ff"))
at(0x2963e29,bytes.fromhex("48 83 c3 08 49 3b dd 75 de"))
at(0x251d665,bytes.fromhex("49 8b f8"))
at(0x251d6c4,bytes.fromhex("48 89 7d cf"))
at(0x251d6c8,bytes.fromhex("0f 28 4d cf"))
at(0x251d6d4,bytes.fromhex("0f 11 4d f7"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3ee2520+0x10))[0]-pe.base==0x253bda0
at(0x253bdb4,bytes.fromhex("4c 8b 41 18"))
at(0x253bdbf,bytes.fromhex("ff 50 08"))
# The city-start constructor calls the separately identified city center
# routine and installs this vtable. Its +8 method iterates pieces, checks
# intersection, and forwards the same incoming RNG to each piece's +0x20
# method. The method's body does not itself draw or reseed the RNG.
at(0x2b7a266,bytes.fromhex("48 8d 05 bb 3a 41 01 48 89 01"))
at(0x2b7a2ef,bytes.fromhex("e8 cc d1 5c 00"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f8dd28+8))[0]-pe.base==0x2525fe0
at(0x2526006,bytes.fromhex("4d 8b f0"))
at(0x2526048,bytes.fromhex("48 8b 01 4c 8b cb 4d 8b c6 49 8b d7 ff 50 20"))
at(0x252605a,bytes.fromhex("48 83 c7 08 48 3b fd 75 ae"))
# The city-center piece factory (called via 0x3faaac0 slot +0x10) constructs a
# piece with vtable 0x3faaaf0. Its placement method saves its RNG argument and
# passes it to the contained pool element's +0x38 method on both branches.
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3faaac0+0x10))[0]-pe.base==0x31478e0
at(0x3147955,bytes.fromhex("e8 d6 fd ff ff"))
at(0x3147892,bytes.fromhex("48 8d 05 57 32 e6 00"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3faaaf0+0x20))[0]-pe.base==0x25182c0
at(0x25182ec,bytes.fromhex("4d 8b e0"))
at(0x2518332,bytes.fromhex("4c 8b 50 38"))
at(0x2518375,bytes.fromhex("4c 89 64 24 28"))
at(0x2518384,bytes.fromhex("41 ff d2"))
at(0x25183df,bytes.fromhex("4c 8b 50 38"))
at(0x251842a,bytes.fromhex("4c 89 64 24 28"))
at(0x2518441,bytes.fromhex("41 ff d2"))
# The city-center registration constructs a pool element with this vtable;
# its +0x38 implementation forwards its sixth argument as the fifth argument
# to a loaded template's +8 virtual function. The template class whose +8
# method is 0x2514c00 performs the audited chest-seed assignment above.
at(0x2c46095,bytes.fromhex("e8 56 ef b0 ff"))
at(0x275501e,bytes.fromhex("48 8d 05 03 e7 7e 01 48 89 01"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f43728+0x38))[0]-pe.base==0x2755890
at(0x27558d1,bytes.fromhex("4c 8b a5 88 01 00 00"))
at(0x2755b4c,bytes.fromhex("4c 89 64 24 20"))
at(0x2755b5e,bytes.fromhex("ff 50 08"))
at(0x2514352,bytes.fromhex("48 8d 05 ef e2 9c 01 48 89 01"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3ee2648+8))[0]-pe.base==0x2514c00
print("1.19.0.5 template chest-seed call-site audit passed")
