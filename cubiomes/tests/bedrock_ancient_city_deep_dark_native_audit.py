"""Check 1.19.0.5 native deep-dark biome parameter construction.

Static instruction and data audit only; does not execute the game or prove
the order of the complete biome classifier tree.
"""
import struct
import subprocess
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
pe = probe.NativePE(Path(sys.argv[1]))

def at(address, expected):
    actual = pe.data[pe.offset(address):pe.offset(address)+len(expected)]
    if actual != expected:
        raise AssertionError(f"instruction changed at RVA {address:#x}")

def values(address):
    return struct.unpack_from("<qq", pe.data, pe.offset(address))

assert pe.data[pe.offset(0x3747550):pe.offset(0x3747550)+10] == b"deep_dark\0"
assert pe.data[pe.offset(0x3747400):pe.offset(0x3747400)+16] == b"dripstone_caves\0"
assert pe.data[pe.offset(0x3747540):pe.offset(0x3747540)+11] == b"lush_caves\0"
# Initial surface pass sends the default mushroom-island registry object,
# full T/H/E/W and the far-ocean continentalness interval to the paired
# surface emitter. That emitter provides depths zero and 10000.
assert pe.data[pe.offset(0x370c6f0):pe.offset(0x370c6f0)+16] == b"mushroom_island\0"
at(0x2937f13,bytes.fromhex("f2 0f 10 05 d5 47 dd 00"))
at(0x2937f21,bytes.fromhex("8b 05 d1 47 dd 00"))
at(0x2937f2b,bytes.fromhex("0f b7 05 ca 47 dd 00"))
at(0x2937f37,bytes.fromhex("0f b6 05 c0 47 dd 00"))
at(0x2937f4f,bytes.fromhex("e8 2c 8f cf ff"))
at(0x2937f6f,bytes.fromhex("48 89 44 24 48"))
at(0x29382b2,bytes.fromhex("48 0f 44 44 24 48"))
at(0x29382b8,bytes.fromhex("48 89 05 39 0b 7e 01"))
registry_code=subprocess.check_output(["objdump","-d",
    f"--start-address={pe.base+0x2937f6f}",f"--stop-address={pe.base+0x29382b8}",
    str(pe.path)],text=True)
stack_refs=[line.strip() for line in registry_code.splitlines() if "0x48(%rsp)" in line]
assert len(stack_refs)==2 and stack_refs[0].startswith("142937f6f:") and stack_refs[1].startswith("1429382b2:"),stack_refs
at(0x2a8f242,bytes.fromhex("e8 39 6b 11 00"))
at(0x2a8f269,bytes.fromhex("e8 32 71 11 00"))
at(0x2ba63df,bytes.fromhex("48 8b 05 12 2a 57 01"))
at(0x2ba63e6,bytes.fromhex("4c 8d 3d 13 9c 40 01"))
at(0x2ba63fa,bytes.fromhex("48 8d 05 1f 9d 40 01"))
at(0x2ba6414,bytes.fromhex("e8 67 22 00 00"))
assert values(0x3fb0120)==(-12000,-10499)
# The first ocean table entry is deep_frozen_ocean. The first temperature
# interval and deep-ocean continentalness range are emitted at both depths.
assert pe.data[pe.offset(0x370c9a0):pe.offset(0x370c9a0)+18] == b"deep_frozen_ocean\0"
at(0x2939270,bytes.fromhex("4c 8d 0d 29 37 dd 00"))
at(0x2939291,bytes.fromhex("e8 ea 7b cf ff"))
at(0x29392ac,bytes.fromhex("e8 3f 7e ce ff"))
at(0x29392b1,bytes.fromhex("48 8b d8"))
at(0x29393aa,bytes.fromhex("48 0f 44 c3"))
at(0x29393ae,bytes.fromhex("48 89 05 c3 fb 7d 01"))
at(0x2ba5e0b,bytes.fromhex("48 8b 05 66 31 57 01 48 89 41 20"))
at(0x2ba6421,bytes.fromhex("48 8d 3d e8 9b 40 01"))
at(0x2ba6428,bytes.fromhex("49 83 c6 48"))
at(0x2ba6447,bytes.fromhex("49 8b 5e d8"))
at(0x2ba644f,bytes.fromhex("0f 10 07"))
at(0x2ba645c,bytes.fromhex("0f 10 0d cd 9c 40 01"))
assert values(0x3fb0010)==(-10000,-4499)
assert values(0x3fb0130)==(-10499,-4550)
# The other four deep-ocean temperature entries use default ocean registry
# objects. Together with deep_frozen_ocean they cover the full temperature
# interval. Registry customization and experimental replacement are outside
# this default-factory certificate.
for address,name in ((0x370c6d8,b'deep_ocean\0'),(0x370c6c8,b'warm_ocean\0'),
                     (0x370c950,b'deep_lukewarm_ocean\0'),
                     (0x370c930,b'deep_cold_ocean\0')):
    assert pe.data[pe.offset(address):pe.offset(address)+len(name)]==name
for address,code in ((0x2938de7,'e8 04 83 ce ff 48 89 44 24 50'),
                     (0x2938d9d,'f2 0f 10 05 33 39 dd 00'),
                     (0x2938e2e,'f2 0f 10 05 92 38 dd 00'),
                     (0x2939017,'4c 8d 0d 32 39 dd 00'),
                     (0x293912e,'f2 0f 10 05 fa 37 dd 00'),
                     (0x2938e78,'e8 73 82 ce ff 48 89 44 24 48'),
                     (0x2939053,'e8 98 80 ce ff 4c 8b f8'),
                     (0x2939191,'e8 5a 7f ce ff 48 8b f0'),
                     (0x29392f4,'48 8b 0d 9d fc 7d 01 48 85 c9 48 0f 44 4c 24 50 48 89 0d 8d fc 7d 01'),
                     (0x293930b,'48 8b 05 3e fc 7d 01 48 85 c0 48 0f 44 44 24 48 48 89 05 2e fc 7d 01'),
                     (0x293934c,'48 8b 05 15 fc 7d 01 48 85 c0 49 0f 44 c7 48 89 05 07 fc 7d 01'),
                     (0x2939376,'48 8b 05 0b fc 7d 01 48 85 c0 48 0f 44 c6 48 89 05 fd fb 7d 01'),
                     (0x2ba5e16,'48 8b 05 6b 31 57 01 48 89 41 28'),
                     (0x2ba5e21,'48 8b 05 70 31 57 01 48 89 41 30'),
                     (0x2ba5e2c,'48 8b 05 35 31 57 01 48 89 41 38'),
                     (0x2ba5e37,'48 8b 0d 12 31 57 01'),
                     (0x2ba5ebe,'49 89 4d 40'),
                     (0x2ba667d,'48 8d 05 dc 99 40 01 48 83 c7 10 4d 8d 76 08 48 3b f8 0f 8c ab fd ff ff')):
    at(address,bytes.fromhex(code))
assert [values(0x3fb0010+16*i) for i in range(5)]==[
    (-10000,-4499),(-4499,-1500),(-1500,2000),(2000,5500),(5500,10000)]
# The following ocean row spans [-4550,-1899] and uses five more ordinary
# default ocean registry entries with the same temperature intervals and full
# humidity/erosion/weirdness ranges. It uses the paired surface emitter.
assert values(0x3fb0140)==(-4550,-1899)
for address,name in ((0x370c6e4,b'ocean\0'),(0x370c968,b'lukewarm_ocean\0'),
                     (0x370c940,b'cold_ocean\0'),(0x370c9b8,b'frozen_ocean\0')):
    assert pe.data[pe.offset(address):pe.offset(address)+len(name)]==name
for address,code in ((0x2938d12,'8b 05 cc 39 dd 00'),
                     (0x2938d57,'e8 94 83 ce ff 48 89 45 80'),
                     (0x2938f6d,'f2 0f 10 05 f3 39 dd 00'),
                     (0x2938fc3,'e8 28 81 ce ff 4c 8b e8'),
                     (0x293909b,'f2 0f 10 05 9d 38 dd 00'),
                     (0x29390ea,'e8 01 80 ce ff 4c 8b f0'),
                     (0x29391d5,'f2 0f 10 05 db 37 dd 00'),
                     (0x293921d,'e8 ce 7e ce ff 48 8b f8'),
                     (0x29392de,'48 8b 0d ab fc 7d 01 48 85 c9 48 0f 44 4d 80 48 89 0d 9c fc 7d 01'),
                     (0x2939337,'48 8b 05 22 fc 7d 01 48 85 c0 49 0f 44 c5 48 89 05 14 fc 7d 01'),
                     (0x2939361,'48 8b 05 18 fc 7d 01 48 85 c0 49 0f 44 c6 48 89 05 0a fc 7d 01'),
                     (0x293938b,'48 8b 05 de fb 7d 01 48 85 c0 48 0f 44 c7 48 89 05 d0 fb 7d 01'),
                     (0x2ba5e3e,'48 8b 05 2b 31 57 01 49 89 45 48 48 8b 05 30 31 57 01 49 89 45 50 48 8b 05 35 31 57 01 49 89 45 58'),
                     (0x2ba5e5f,'48 8b 05 fa 30 57 01 49 89 45 60'),
                     (0x2ba5ebe,'49 89 4d 40 49 89 4d 68'),
                     (0x2ba6658,'49 8b 06 4d 8b cf 48 89 44 24 40 4c 8b c7 4c 89 7c 24 30 48 8b d6 4c 89 7c 24 28 4c 89 6c 24 20 e8 03 20 00 00')):
    at(address,bytes.fromhex(code))
for begin,end,needle,expected in (
        (0x2938d5c,0x29392ed,'[rbp-0x80]',('142938d5c:','1429392e8:')),
        (0x2938fc8,0x2939345,'r13,',('142938fc8:',)),
        (0x29390ef,0x293936f,'r14,',('1429390ef:',)),
        (0x2939222,0x2939399,'rdi,',('142939222:',))):
    code=subprocess.check_output(['objdump','-d','-Mintel',
        f'--start-address={pe.base+begin}',f'--stop-address={pe.base+end}',
        str(pe.path)],text=True)
    hits=[line.strip().split()[0] for line in code.splitlines() if needle in line]
    assert tuple(hits)==expected,(hex(begin),hits)
# Check that the selected registry objects remain in their saved locations
# until the default globals are assigned.
for begin,end,needle,expected in (
        (0x2938dec,0x2939304,'[rsp+0x50]',('142938dec:','1429392fe:')),
        (0x2938e7d,0x293931b,'[rsp+0x48]',('142938e7d:','142939315:')),
        (0x2939058,0x293935a,'r15,',('142939058:',)),
        (0x2939196,0x2939384,'rsi,',('142939196:',))):
    code=subprocess.check_output(['objdump','-d','-Mintel',
        f'--start-address={pe.base+begin}',f'--stop-address={pe.base+end}',
        str(pe.path)],text=True)
    hits=[line.strip().split()[0] for line in code.splitlines() if needle in line]
    assert tuple(hits)==expected,(hex(begin),hits)
ocean_code=subprocess.check_output(["objdump","-d",
    f"--start-address={pe.base+0x29392b1}",f"--stop-address={pe.base+0x29393ae}",
    str(pe.path)],text=True)
ocean_rbx=[line.strip() for line in ocean_code.splitlines() if "%rbx" in line]
assert len(ocean_rbx)==2 and ocean_rbx[0].startswith("1429392b1:") and ocean_rbx[1].startswith("1429393aa:"),ocean_rbx
# Five adjacent weirdness slices cover [-4000,4000]. The three helper
# variants emit swamp across the full temperature range when the feature is
# disabled, or split it into adjacent swamp and mangrove ranges when enabled.
for i,interval,target in ((4,(-4000,-2666),0x2ba66d0),
                          (5,(-2666,-500),0x2ba7a00),
                          (6,(-500,500),0x2ba80d0),
                          (7,(500,2666),0x2ba7a00),
                          (8,(2666,4000),0x2ba66d0)):
    load=0x2a8f26e+0x26*i
    code=pe.data[pe.offset(load):pe.offset(load)+8]
    assert code[:4]==bytes.fromhex("66 0f 6f 05")
    assert values(load+8+struct.unpack_from("<i",code,4)[0])==interval
    site=0x2a8f28f+0x26*i
    code=pe.data[pe.offset(site):pe.offset(site)+5]
    assert code[0]==0xe8 and site+5+struct.unpack_from("<i",code,1)[0]==target
assert pe.data[pe.offset(0x370c500):pe.offset(0x370c500)+10]==b"swampland\0"
assert pe.data[pe.offset(0x3747560):pe.offset(0x3747560)+15]==b"mangrove_swamp\0"
at(0x2937942,bytes.fromhex("f2 0f 10 05 b6 4b dd 00"))
at(0x2937970,bytes.fromhex("e8 0b 95 cf ff 4c 8b e8"))
at(0x2937c53,bytes.fromhex("49 0f 44 c5 48 89 05 2a 11 7e 01"))
at(0x293a0e1,bytes.fromhex("48 8d 15 78 d4 e0 00"))
at(0x293a125,bytes.fromhex("48 89 0d 7c ed 7d 01"))
for address,target in ((0x2ba67cf,0x3fb0020),(0x2ba67e7,0x3fb0038),
                       (0x2ba683e,0x3fb0040),(0x2ba684a,0x3fb0058),
                       (0x2ba7b00,0x3fb0020),(0x2ba7b18,0x3fb0038),
                       (0x2ba7b70,0x3fb0040),(0x2ba7b7c,0x3fb0058),
                       (0x2ba83d9,0x3fb0020),(0x2ba83e8,0x3fb0038),
                       (0x2ba843b,0x3fb0040),(0x2ba8446,0x3fb0058),
                       (0x2ba67ae,0x3fb0170),(0x2ba67bd,0x3fb0198),
                       (0x2ba6817,0x3fb0170),(0x2ba682f,0x3fb0198),
                       (0x2ba7adf,0x3fb0170),(0x2ba7aee,0x3fb0198),
                       (0x2ba7b49,0x3fb0170),(0x2ba7b61,0x3fb0198),
                       (0x2ba83c8,0x3fb0198),(0x2ba8417,0x3fb0160),
                       (0x2ba842d,0x3fb0198)):
    code=pe.data[pe.offset(address):pe.offset(address)+7]
    assert code[:3]==bytes.fromhex("48 8b 05") and address+7+struct.unpack_from("<i",code,3)[0]==target
for address,target in ((0x2ba6812,0x2ba8680),(0x2ba6898,0x2ba8680),
                       (0x2ba7b44,0x2ba8680),(0x2ba7bcc,0x2ba8680),
                       (0x2ba8412,0x2ba8680),(0x2ba847d,0x2ba8680)):
    code=pe.data[pe.offset(address):pe.offset(address)+5]
    assert code[0]==0xe8 and address+5+struct.unpack_from("<i",code,1)[0]==target
assert values(0x3fb0020)[0]==-4499 and values(0x3fb0030)[1]==2000
assert values(0x3fb0040)[0]==2000 and values(0x3fb0050)[1]==10000
assert values(0x3fb0110)==(5500,10000)
assert values(0x3fb0160)[0]==values(0x3fb0170)[0]==-1099
assert values(0x3fb0190)[1]==10000
# Central weirdness emits frozen river (cold) and river (remaining
# temperatures) for the same near-inland and erosion interval. Their union
# provides another non-Deep-Dark distance box in the default registry.
assert values(0x38609e0)==(-500,500)
assert values(0x3fb0170)==(-1099,299)
assert values(0x3fb00b0)[0]==-10000 and values(0x3fb00c0)[1]==-3750
assert pe.data[pe.offset(0x370c4f8):pe.offset(0x370c4f8)+6]==b'river\0'
assert pe.data[pe.offset(0x370c720):pe.offset(0x370c720)+13]==b'frozen_river\0'
for address,code in ((0x29379f8,'8b 05 fa 4a dd 00'),
                     (0x2937a22,'e8 59 94 cf ff 4c 8b f0'),
                     (0x2937c5e,'48 8b 05 b3 11 7e 01 48 85 c0 49 0f 44 c6 48 89 05 a5 11 7e 01'),
                     (0x2937d66,'f2 0f 10 05 b2 49 dd 00'),
                     (0x2937d93,'e8 e8 90 cf ff 4c 8b e0'),
                     (0x2938267,'48 8b 0d b2 0b 7e 01 48 85 c9 49 0f 44 cc 48 89 0d a4 0b 7e 01'),
                     (0x2ba5df2,'0f 11 01 48 8b 05 24 a2 40 01 48 89 41 10 48 8b 05 51 a2 40 01 48 89 41 18'),
                     (0x2ba81a2,'48 8b 05 07 7f 40 01 48 8d 3d c0 7f 40 01 48 89 45 e0 4c 8d 0d 45 7e 40 01 48 8b 05 06 7f 40 01 4d 8b c6 48 89 45 e8 48 8b d3 48 8b 05 4d 0c 57 01 48 89 44 24 40 48 8d 45 e0 48 89 74 24 30 48 89 44 24 28 48 89 7c 24 20 e8 90 04 00 00'),
                     (0x2ba81f0,'48 8b 05 b9 7e 40 01 4c 8d 0d 02 7e 40 01 48 89 45 e0 4d 8d 46 10 48 8b 05 bb 7e 40 01 48 8b d3 48 89 45 e8 48 8b 05 fd 0b 57 01 48 89 44 24 40 48 8d 45 e0 48 89 74 24 30 48 89 44 24 28 48 89 7c 24 20 e8 48 04 00 00')):
    at(address,bytes.fromhex(code))
for begin,end,needle,expected in ((0x2937a27,0x2937c6c,'r14,','142937a27:'),
                                  (0x2937d98,0x2938275,'r12,','142937d98:')):
    code=subprocess.check_output(['objdump','-d','-Mintel',
        f'--start-address={pe.base+begin}',f'--stop-address={pe.base+end}',
        str(pe.path)],text=True)
    hits=[line.strip().split()[0] for line in code.splitlines() if needle in line]
    assert hits==[expected],(hex(begin),hits)
# Coast entries for all five central weirdness slices: the outer helpers use
# stone beach over erosion [-10000,-2224], while the central helper uses the
# two already-audited river objects over [-10000,-3750]. Their common subset
# is a single non-Deep-Dark coast box at depth 10000.
assert pe.data[pe.offset(0x370c7d0):pe.offset(0x370c7d0)+12]==b'stone_beach\0'
assert values(0x3fb0150)==(-1899,-1099)
assert values(0x3fb00d0)[1]==-2224
for address,code in ((0x2938502,'f2 0f 10 05 c6 42 dd 00'),
                     (0x2938559,'e8 92 8b ce ff 48 8b f8'),
                     (0x29385e1,'48 8b 0d 48 09 7e 01 48 85 c9 48 0f 44 cf 48 89 0d 3a 09 7e 01'),
                     (0x2ba66f6,'48 8b 05 b3 99 40 01 4c 8d 0d fc 98 40 01 48 89 44 24 50 49 8b f8 48 8b 05 c5 99 40 01 48 8b f2 48 89 44 24 58 4c 8b f9 48 8b 05 0b 28 57 01 48 89 44 24 40 48 8d 44 24 50 4c 89 44 24 30 4c 8d 05 c5 98 40 01 48 89 44 24 28 48 8d 05 09 9a 40 01 48 89 44 24 20 e8 2f 1f 00 00'),
                     (0x2ba7a26,'48 8b 05 83 86 40 01 4c 8d 0d cc 85 40 01 48 89 44 24 58 4d 8b e8 48 8b 05 95 86 40 01 48 8b fa 48 89 44 24 60 4c 8b e1 48 8b 05 db 14 57 01 48 89 44 24 40 48 8d 44 24 58 4c 89 44 24 30 4c 8d 05 95 85 40 01 48 89 44 24 28 48 8d 05 d9 86 40 01 48 89 44 24 20 e8 ff 0b 00 00'),
                     (0x2ba80ec,'48 8b 05 bd 7f 40 01 4c 8d 25 56 80 40 01 49 83 78 08 00 4c 8d 0d fa 7e 40 01 48 89 45 e0 49 8b f0 48 8b 05 b4 7f 40 01 48 8b da 48 89 45 e8 4c 8b f1 48 8b 05 fb 0c 57 01 48 0f 4c 05 03 0e 57 01 48 89 44 24 40 48 8d 45 e0 4c 89 44 24 30 4c 8b c1 48 89 44 24 28 4c 89 64 24 20 e8 33 05 00 00'),
                     (0x2ba814d,'48 8b 05 5c 7f 40 01 4c 8d 0d a5 7e 40 01 48 83 7e 08 00 4d 8d 46 10 48 89 45 e0 48 8b d3 48 8b 05 56 7f 40 01 48 89 45 e8 48 8b 05 9b 0c 57 01 48 0f 4c 05 ab 0d 57 01 48 89 44 24 40 48 8d 45 e0 48 89 74 24 30 48 89 44 24 28 4c 89 64 24 20 e8 de 04 00 00')):
    at(address,bytes.fromhex(code))
stone_code=subprocess.check_output(['objdump','-d','-Mintel',
    f'--start-address={pe.base+0x293855e}',f'--stop-address={pe.base+0x29385ef}',
    str(pe.path)],text=True)
assert [line.strip().split()[0] for line in stone_code.splitlines() if 'rdi,' in line]==['14293855e:']
at(0x2939f67,bytes.fromhex("48 8d 15 d2 d5 e0 00"))
at(0x2939fbb,bytes.fromhex("48 89 0d ee ee 7d 01"))
at(0x2939fc2,bytes.fromhex("48 8d 15 37 d4 e0 00"))
at(0x293a016,bytes.fromhex("48 89 0d 13 ee 7d 01"))
at(0x2a8f45c,bytes.fromhex("48 8b 05 cd 99 68 01"))
at(0x2a8f468,bytes.fromhex("48 8d 05 31 0d 52 01"))
at(0x2a8f485,bytes.fromhex("e8 56 95 11 00"))
at(0x2a8f48a,bytes.fromhex("48 8b 05 1f 9a 68 01"))
at(0x2a8f49b,bytes.fromhex("4c 8d 0d 0e 0d 52 01"))
at(0x2a8f4a9,bytes.fromhex("e8 32 95 11 00"))
assert values(0x3fb01a0) == (8000, 10000)
assert values(0x3fb01b0) == (6999, 10000)
# Registry conditionally stores the deep-dark object in this global slot.
at(0x293a0da, bytes.fromhex("48 89 0d d7 ed 7d 01"))
# The biome factory loads that slot and builds an erosion interval from two
# integer constants before invoking the deep-dark emission helper.
at(0x2a8f4ae, bytes.fromhex("48 8b 0d 03 9a 68 01"))
at(0x2a8f4ba, bytes.fromhex("48 8b 05 ef 0b 52 01"))
at(0x2a8f4c6, bytes.fromhex("48 8b 05 fb 0b 52 01"))
at(0x2a8f4e8, bytes.fromhex("e8 53 96 11 00"))
assert values(0x3fb0000) == (-10000, 10000)
assert values(0x3fb00b0)[0] == -10000
assert values(0x3fb00c8)[0] == -3750
assert values(0x3860a80) == (11000, 11000)
assert values(0x3860a70) == (10000, 10000)
assert values(0x3860a30) == (2000, 8999)
# The helper emits full, full, full, supplied erosion, depth, full.
at(0x2ba8b5c, bytes.fromhex("0f 10 15 9d 74 40 01"))
at(0x2ba8b63, bytes.fromhex("33 c9"))  # zero climate offset
at(0x2ba8b6d, bytes.fromhex("66 0f 6f 0d 0b 7f cb 00"))
at(0x2ba8b94, bytes.fromhex("0f 10 00"))
at(0x2ba8ba7, bytes.fromhex("0f 29 84 24 30 01 00 00"))
at(0x2ba8baf, bytes.fromhex("0f 29 8c 24 40 01 00 00"))
at(0x2ba8bcb, bytes.fromhex("49 89 8b 68 ff ff ff"))
# The common surface-pair emitter writes zero depth on its first emission,
# and loads the fixed [10000,10000] depth for its second emission. The cave
# helper instead loads [2000,8999]. This identifies these helper inputs, not
# the full set/order of all biome entries or a complete classifier.
at(0x2ba86ea, bytes.fromhex("0f 57 d2"))
at(0x2ba8746, bytes.fromhex("0f 29 55 40"))
at(0x2ba87f0, bytes.fromhex("66 0f 6f 15 78 82 cb 00"))
at(0x2ba8a19, bytes.fromhex("66 0f 6f 15 0f 80 cb 00"))
at(0x2ba8a6d, bytes.fromhex("0f 29 94 24 40 01 00 00"))
# The initial factory pass also emits depth 0 and 10000. Direct call targets
# to the leaf-append helper are limited to that initial pass, the surface pair
# helper, the cave helper, and the Deep Dark helper in this pinned executable.
at(0x2ba6419,bytes.fromhex("66 0f 6f 3d 4f a6 cb 00"))
at(0x2ba6436,bytes.fromhex("0f 57 f6"))
at(0x2ba64c5,bytes.fromhex("0f 29 75 70"))
at(0x2ba65c3,bytes.fromhex("0f 29 bd 50 01 00 00"))
append_callers=set()
for site in pe.xrefs(0x2ba8930,calls=True):
    try:
        append_callers.add(pe.function(site)[0])
    except ValueError:
        raise AssertionError(f"append caller outside unwind table: {site:#x}")
assert append_callers=={0x2ba63a0,0x2ba8680,0x2ba89e0,0x2ba8b40},append_callers
# The structure registry constructs type 15 with the deep-dark biome object's
# ID in its allowed-biome list. Its vtable's +0x30 factory creates the native
# ancient-city start, linking the allowed ID to that structure rather than to
# a different Deep Dark feature. This does not identify sampling coordinates.
at(0x28ead49,bytes.fromhex("41 b0 0f"))
at(0x28ead51,bytes.fromhex("e8 fa 20 c3 ff"))
at(0x28ead57,bytes.fromhex("48 8d 05 e2 2f 6a 01 48 89 06"))
at(0x28ead75,bytes.fromhex("4c 8b 05 3c e1 82 01 49 83 c0 78"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f8dd40+0x30))[0]-pe.base==0x2b7a170
at(0x2b7a1ee,bytes.fromhex("e8 1d 00 00 00"))
at(0x2b7a2ef,bytes.fromhex("e8 cc d1 5c 00"))
# After checking the candidate chunk, the native structure method passes
# chunk-origin X/Z (chunk coordinate << 4), Y=-27, zero as the next argument,
# and its allowed-biome list to a virtual +0x18 method. This audit does not
# resolve that virtual callee's internal sampling or coordinate adjustments.
at(0x2b7a0cb,bytes.fromhex("c1 e2 04"))
at(0x2b7a0dc,bytes.fromhex("41 c1 e1 04"))
at(0x2b7a10c,bytes.fromhex("41 b8 e5 ff ff ff"))
at(0x2b7a115,bytes.fromhex("c7 44 24 20 00 00 00 00"))
at(0x2b7a123,bytes.fromhex("41 ff d2"))
# The modern source is created by the native biome factory and installs a
# vtable whose +0x18 method is the area traversal. Radius zero visits exactly
# the supplied X/Z/Y, provided Y lies inside the source bounds. Its +0x20
# lookup forwards those block coordinates to the source backend; an already
# generated chunk maps them to quart cells with floor division by four.
at(0x2a8c9f6,bytes.fromhex("e8 75 27 00 00"))
at(0x2a8c9fe,bytes.fromhex("48 8d 97 28 0c 00 00"))
at(0x2a8fdde,bytes.fromhex("e8 cd 15 00 00"))
at(0x2a91424,bytes.fromhex("e8 b7 03 00 00"))
at(0x2a91845,bytes.fromhex("48 8d 05 4c 36 4f 01 48 89 06"))
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f84e98+0x18))[0]-pe.base==0x296d2d0
assert struct.unpack_from("<Q",pe.data,pe.offset(0x3f84e98+0x20))[0]-pe.base==0x2a90f00
at(0x296d2e1,bytes.fromhex("44 8b 94 24 a0 00 00 00 44 8b fa"))
at(0x296d304,bytes.fromhex("47 8d 1c 17"))
at(0x296d326,bytes.fromhex("41 2b ca"))
at(0x296d336,bytes.fromhex("45 2b fa"))
at(0x296d370,bytes.fromhex("49 8b 06 44 8b cf 44 8b c3 41 8b d7 49 8b ce ff 50 20"))
at(0x2a90fea,bytes.fromhex("e8 01 02 12 00"))
at(0x2bb1262,bytes.fromhex("41 8b 1e c1 fb 1f 8b c3 41 2b 06 99 83 e2 03 03 c2 c1 f8 02 2b d8"))
at(0x2bb1278,bytes.fromhex("45 8b 5e 04 41 c1 fb 1f 41 8b c3 41 2b 46 04"))
at(0x2bb1293,bytes.fromhex("45 8b 56 08 41 c1 fa 1f 41 8b c2 41 2b 46 08"))
# The cache helper is not a simple unconditional lookup of the saved biome:
# it computes a horizontal noise-dependent value before returning the cached
# biome pointer, and can instead return NULL so the caller uses its fallback.
# This audit pins the decision path without identifying all cache contents.
# In the generic 1.19 LevelChunk record dispatcher, ConversionData (0x37)
# has a handler, while BlendingData (0x40) goes to the default return. This
# does not rule out a separate loader for 0x40 or identify the cache provider.
at(0x21c365c,bytes.fromhex('8d 42 d5 83 f8 4b 0f 87 98 04 00 00'))
at(0x21c3671,bytes.fromhex('0f b6 84 02 80 3b 1c 02 8b 8c 82 2c 3b 1c 02'))
for tag,expected in ((0x37,0x21c39cb),(0x40,0x21c3b00)):
    slot=pe.data[pe.offset(0x21c3b80+tag-0x2b)]
    assert struct.unpack_from('<I',pe.data,pe.offset(0x21c3b2c+slot*4))[0]==expected
at(0x21c39cb,bytes.fromhex('48 8d 4d df ff 15 83 fc c1 01'))
at(0x21c3b00,bytes.fromhex('b0 01'))
at(0x2bb12cb,bytes.fromhex("e8 30 13 09 00"))
at(0x2bb12d3,bytes.fromhex("48 85 c0 75 46"))
# The cache helper gets source[0]+0x118. The uncached climate sampler also
# uses +0x118 for its X/Z warp (the model's NP_SHIFT), and both paths invoke
# the same two octave samplers with the field's amplitude. This establishes
# field identity, not cache-entry discovery or independent 1.19 seed parity.
at(0x2bb1258,bytes.fromhex('4c 8b 0e 49 81 c1 18 01 00 00'))
at(0x2ae5560,bytes.fromhex('48 8d b9 18 01 00 00'))
at(0x2ae5578,bytes.fromhex('48 8d 4f 18'))
at(0x2ae5605,bytes.fromhex('e8 76 7c c7 ff'))
at(0x2ae561c,bytes.fromhex('e8 5f 7c c7 ff'))
at(0x2c426b1,bytes.fromhex('48 8d 4d 18'))
# A cached byte of 255 is missing. Other bytes index the runtime registry's
# +0x3f0 pointer vector, and null/out-of-range entries miss. Registration
# stores the object's numeric +0x78 ID into that vector; the dynamic name-ID
# mapping still prevents assigning a universal Deep Dark byte from this audit.
at(0x2c42678,bytes.fromhex('3c ff 0f 84 e0 00 00 00'))
at(0x2c42680,bytes.fromhex('48 8b 9f f0 03 00 00 8b c8 48 8b 87 f8 03 00 00 48 2b c3 48 c1 f8 03 3b c8 0f 8d c1 00 00 00 48 8b 1c cb 48 85 db 0f 84 b4 00 00 00'))
at(0x2630f1a,bytes.fromhex('48 63 6f 78 49 8b 86 f8 03 00 00 49 2b 86'))
at(0x2630f45,bytes.fromhex('49 8b 86 f0 03 00 00 48 8d 14 e8'))
at(0x2630f5c,bytes.fromhex('48 8b 0a 48 89 3a'))
at(0x26334c4,bytes.fromhex('8b 89 18 04 00 00 e8 51 ef fe ff 8b f8 44 8d 40 01 44 89 83 18 04 00 00'))
at(0x2c426c3,bytes.fromhex("f3 41 0f 2a 7b 08"))
at(0x2c426ce,bytes.fromhex("f3 0f 59 3d de c6 c1 00"))
at(0x2c426da,bytes.fromhex("f3 0f 59 35 d2 c6 c1 00"))
at(0x2c426e5,bytes.fromhex("f3 0f 59 1d 2f cb c1 00"))
at(0x2c426f0,bytes.fromhex("f3 0f 59 0d 24 cb c1 00"))
at(0x2c426f8,bytes.fromhex("e8 83 ab b1 ff"))
at(0x2c4270d,bytes.fromhex("e8 6e ab b1 ff"))
at(0x2c42717,bytes.fromhex("f3 44 0f 58 c0"))
at(0x2c4271c,bytes.fromhex("f3 0f 10 06"))
at(0x2c42720,bytes.fromhex("f3 0f 59 05 7c c4 c1 00"))
at(0x2c4272d,bytes.fromhex("f3 44 0f 59 45 30"))
at(0x2c42733,bytes.fromhex("f3 44 0f 59 05 f4 c6 c1 00"))
at(0x2c4273c,bytes.fromhex("f3 44 0f 58 c0"))
at(0x2c42741,bytes.fromhex("44 0f 2f 05 c3 ca c1 00"))
at(0x2c4274b,bytes.fromhex("45 0f 2f c1"))
at(0x2c42751,bytes.fromhex("44 0f 2f 05 37 c8 c1 00"))
at(0x2c4275b,bytes.fromhex("48 8b c3 eb 02 33 c0"))
# The cache's per-column float is copied from the intermediate cache and is
# populated with the nearest eligible 5x5 perimeter sample distance, capped
# at a 28-quart search radius. A resolved destination can suppress updates;
# this checks the distance path, not how sample metadata is obtained or
# whether a particular world has an eligible cached entry.
at(0x2c42c5e,bytes.fromhex('be f9 ff ff ff'))
at(0x2c42c70,bytes.fromhex('45 8b 27 44 03 e6 bf f9 ff ff ff 44 8b f6 44 0f af f6 8b c7 0f af c7 41 03 c6 83 f8 40 7f 5a'))
at(0x2c42c8f,bytes.fromhex('8d 46 01 83 f8 02 77 0d 8d 47 01 83 f8 02 77 05 41 b0 01 eb 03 45 32 c0'))
at(0x2c42ce9,bytes.fromhex('ff c7 83 ff 07 7e 92 ff c6 83 fe 07 0f 8e 75 ff ff ff'))
for address,code in ((0x2c430a9,'45 8b 10 4c 8b f2 45 8b 58 04 4c 8b e1'),
                     (0x2c43112,'41 c1 e2 04 41 c1 e3 04'),
                     (0x2c431e0,'42 8d 04 3b 33 ed 66 44 0f 6e d8 45 0f 5b db'),
                     (0x2c43200,'41 8d 04 29 48 c7 44 24 50 00 00 00 00 66 44 0f 6e d0 41 0f 28 ed 45 0f 5b d2'),
                     (0x2c4327d,'0f 57 c9 41 8d 04 3a 0f 57 c0 0f 57 d2 f3 0f 2a c0 41 8d 04 1b f3 0f 2a c8 f3 41 0f 5c c3 f3 41 0f 5c ca'),
                     (0x2c4330e,'80 bc 0a 3e 01 00 00 00 0f 85 f6 00 00 00'),
                     (0x2c43142,'f3 44 0f 10 2d f9 cc c1 00'),
                     (0x2c4314e,'f3 44 0f 10 25 51 c9 c1 00'),
                     (0x2c43212,'41 0f 28 ed'),
                     (0x2c43234,'83 ff 04 75 09 b8 0f 00 00 00 2b c3 eb 22 83 fb 04 75 05 8d 47 07 eb 18 85 ff 75 05 8d 43 03 eb 0f 85 db 0f 85 ba 01 00 00 b8 03 00 00 00 2b c7'),
                     (0x2c43271,'66 44 39 44 4e 12 0f 84 9a 01 00 00'),
                     (0x2c432a0,'f3 0f 59 c0 f3 0f 59 c9 f3 0f 58 c8 f3 0f 51 d1 41 0f 2f d4 0f 87 5d 01 00 00'),
                     (0x2c4331c,'0f 2f d5 73 0b 89 7c 24 50 0f 28 ea 89 5c 24 54'),
                     (0x2c43451,'0f 2f 2c 03 73 37'),
                     (0x2c43488,'f3 42 0f 11 2c 0b'),
                     (0x2c4360d,'8b 02 41 89 00'),
                     (0x2c42635,'4e 8d 04 90 49 69 f0 38 01 00 00 48 03 31')):
    at(address,bytes.fromhex(code))
assert struct.unpack_from('<f',pe.data,pe.offset(0x385faa8))[0]==28.0
assert struct.unpack_from('<I',pe.data,pe.offset(0x385fe44))[0]==0x7f7fffff
# A winning boundary copies a byte for each of 96 destination quart-Y cells.
# Its source index accounts for the dimension minimum and source bottom; an
# absent/out-of-range row writes 255. The lookup rejects 255 before gating.
for address,code in ((0x2c43476,'e8 05 0e 00 00'),
                     (0x2c442c0,'49 8b 45 48 8b f3 0f bf 88 d0 00 00 00 44 8b c1 41 c1 f8 1f 41 8b c0 2b c1 99 83 e2 03 03 c2 c1 f8 02 2b f0 41 03 f0'),
                     (0x2c4433c,'80 7c 29 50 00 4c 8d 14 29 74 35 44 8b 45 08'),
                     (0x2c44347,'44 8b 45 08 49 8b 7a 38 41 c1 f8 1f 41 8b c0 2b 45 08 99 83 e2 03 03 c2 c1 f8 02 41 2b c0 03 c6'),
                     (0x2c44365,'03 c6 48 63 c8 49 8b 42 40 48 2b c7 48 3b c8 73 06 0f b6 04 0f eb 02 b0 ff'),
                     (0x2c44381,'49 03 d6 88 84 1a dd 00 00 00 48 ff c3 48 83 fb 60'),
                     (0x2c42643,'0f bf 49 20 44 8b c1 41 c1 f8 1f 41 8b c0 2b c1 99 83 e2 03 03 c2 c1 f8 02 41 03 43 04 41 2b c0 48 63 c8'),
                     (0x2c42670,'0f b6 84 31 ac 00 00 00 3c ff 0f 84')):
    at(address,bytes.fromhex(code))
for address,value in ((0x385edb4,0.2),(0x385f21c,1.0181268453598022),
                      (0x385eba4,1/28),(0x385ee30,2/7),
                      (0x385f20c,1.0),(0x385ef90,0.5)):
    actual=struct.unpack_from("<f",pe.data,pe.offset(address))[0]
    assert abs(actual-value)<1e-7,(hex(address),actual,value)
# On a cache miss the source passes the original block position to the climate
# path. That path converts X/Z to quarts but reads signed block Y directly,
# so a quart-only callback cannot recover the exact -27 block Y.
at(0x2bb12d8,bytes.fromhex("f2 41 0f 10 06"))
at(0x2bb12e3,bytes.fromhex("41 8b 46 08"))
at(0x2bb12f8,bytes.fromhex("e8 43 42 f3 ff"))
at(0x2ae57cd,bytes.fromhex("41 0f bf 46 04"))
print("1.19.0.5 deep-dark parameter construction audit passed")
