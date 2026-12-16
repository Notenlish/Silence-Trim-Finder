"""Read-only pinned-client evidence for surface material kinds and flags.

This audits a scoped constructor chain, not all blocks or custom registries.
"""
import argparse
import json
import re
import struct
from bedrock_native_probe import NativePE
from bedrock_surface_rng_audit import disassemble


def audit(pe, objdump):
    checks = [
        (0x2c57370, r'mov\s+r9,QWORD PTR .*# 0x1453effc8'),
        (0x2c5737c, r'mov\s+r8,QWORD PTR .*# 0x1453effd0'),
        (0x2c57392, r'mov\s+rax,QWORD PTR \[r9\+rcx\*8\]'),
        (0x2ccac52, r'mov\s+rax,QWORD PTR \[rax\+0x18\]'),
        (0x2ccac56, r'mov\s+r9,rax'),
        (0x2ccac63, r'call\s+0x142d519a0'),
        (0x2cce174, r'mov\s+rax,QWORD PTR .*# 0x1453effc8'),
        (0x2cce192, r'mov\s+rax,QWORD PTR \[rax\+0x78\]'),
        (0x2cce196, r'mov\s+r9,rax'),
        (0x2cce1a3, r'call\s+0x142d519a0'),
        (0x2cce794, r'mov\s+rax,QWORD PTR .*# 0x1453effc8'),
        (0x2cce7b2, r'mov\s+rax,QWORD PTR \[rax\+0x78\]'),
        (0x2cce7b6, r'mov\s+r9,rax'),
        (0x2cce7c3, r'call\s+0x142d519a0'),
        (0x2ce1f44, r'mov\s+rax,QWORD PTR .*# 0x1453effc8'),
        (0x2ce1f62, r'mov\s+rax,QWORD PTR \[rax\+0x18\]'),
        (0x2ce1f66, r'mov\s+r9,rax'),
        (0x2ce1f73, r'call\s+0x142d519a0'),
        (0x2d51a88, r'mov\s+QWORD PTR \[r13\+0xd8\],r9'),
        (0x309ca33, r'mov\s+rax,QWORD PTR \[rcx\+0xd8\]'),
        (0x309ca3a, r'cmp\s+BYTE PTR \[rax\+0x8\],0x0'),
        (0x309cd39, r'mov\s+rax,QWORD PTR \[rax\+0xd8\]'),
        (0x309cd40, r'mov\s+eax,DWORD PTR \[rax\]'),
        (0x2c573d7, r'mov\s+QWORD PTR \[rdx\],rax'),
        (0x2c573da, r'add\s+QWORD PTR .*0x8.*# 0x1453effd0'),
    ]
    # Direct rock material loads in the terrain block constructors.
    for load, forward, call in [(0x2d24f12,0x2d24f16,0x2d24f23),
                                (0x2ccedc2,0x2ccedc6,0x2ccedd3),
                                (0x2d25522,0x2d25526,0x2d25533)]:
        checks.extend([(load,r'mov\s+rax,QWORD PTR \[rax\+0x18\]'),
                       (forward,r'mov\s+r9,rax'),
                       (call,r'call\s+0x142d519a0')])
    # Explicit material accessor -> caller stack -> wrapper r8 argument.
    for index,load,call,store,slot,reload,invoke,wrapper in [
        (5,0x2c7a1fc,0x2c7a201,0x2c7a206,0x5700,0x2c7a219,0x2c7a230,0x2ccd4c0),
        (5,0x2c7a45e,0x2c7a463,0x2c7a468,0x5788,0x2c7a47b,0x2c7a492,0x2ccdaa0),
        (6,0x2c7a6c0,0x2c7a6c5,0x2c7a6ca,0x5810,0x2c7a6dd,0x2c7a6f4,0x2ccd4c0),
        (6,0x2c7a94c,0x2c7a951,0x2c7a956,0x58a8,0x2c7a969,0x2c7a980,0x2ccdaa0),
        (3,0x2cb469d,0x2cb46a2,0x2cb46a7,0x10ac8,0x2cb46ba,0x2cb46d1,0x2cc7e00),
        (3,0x2cb4885,0x2cb488a,0x2cb488f,0x10b30,0x2cb48a2,0x2cb48b9,0x2cc7e00),
        (3,0x2cab6ee,0x2cab6f3,0x2cab6f8,0xefc8,0x2cab70b,0x2cab722,0x2cc7e00),
    ]:
        checks.extend([
            (load,rf'mov\s+ecx,{index:#x}'),
            (call,r'call\s+0x142c57370'),
            (store,rf'mov\s+QWORD PTR \[rsp\+{slot:#x}\],rax'),
            (reload,rf'mov\s+r8,QWORD PTR \[rsp\+{slot:#x}\]'),
            (invoke,rf'call\s+{pe.base+wrapper:#x}'),
        ])
    checks.extend([
        (0x2cc9fd2,r'mov\s+r14,r8'),
        (0x2cca090,r'mov\s+r9,r14'),
        (0x2cca09d,r'call\s+0x14309fdf0'),
        (0x309fdfd,r'call\s+0x142d519a0'),
        (0x2ccdad2,r'mov\s+r14,r8'),
        (0x2ccdb90,r'mov\s+r9,r14'),
        (0x2ccdb9d,r'call\s+0x142f016b0'),
        (0x2ccd4f2,r'mov\s+r14,r8'),
        (0x2ccd5b0,r'mov\s+r9,r14'),
        (0x2ccd5bd,r'call\s+0x142f016b0'),
        (0x2f016c5,r'call\s+0x142d519a0'),
        (0x2cc7e32,r'mov\s+r14,r8'),
        (0x2cc7ef0,r'mov\s+r9,r14'),
        (0x2cc7efd,r'call\s+0x142d519a0'),
        (0x2c6c233,r'mov\s+rax,QWORD PTR .*# 0x1453effc8'),
        (0x2c6c23a,r'mov\s+r9,QWORD PTR \[rax\]'),
        (0x2c6c2c2,r'mov\s+r8,r9'),
        (0x2c6c2cd,r'call\s+0x142cc9fa0'),
        # sand_type is property ID67 (not a pointer at global+8).
        (0x7ca3be,r'movsd\s+xmm0,QWORD PTR .*# 0x1443b5db8'),
        (0x7ca3dc,r'mov\s+r9d,0x2'),
        (0x7ca3e7,r'call\s+0x142eade30'),
        (0x2eade3d,r'mov\s+QWORD PTR .*0x43.*# 0x1453ffe28'),
        (0x2eadeaf,r'mov\s+QWORD PTR .*rcx.*# 0x1453ffe20'),
        (0x300a7fc,r'mov\s+rcx,QWORD PTR .*# 0x1453ffe28'),
        (0x2eaddc9,r'call\s+0x142e91fa0'),
        (0x2e91fce,r'xor\s+esi,esi'),
        (0x2e92133,r'mov\s+DWORD PTR \[rsp\+0x30\],esi'),
        (0x2e9214e,r'mov\s+eax,DWORD PTR .*# 0x1442c592c'),
        (0x2e92169,r'mov\s+DWORD PTR \[rsp\+0x58\],0x1'),
        (0x2e92188,r'movzx\s+eax,WORD PTR .*# 0x1442d0080'),
    ])
    for address,expected in [(0x43b5db8,b'sand_type\0'),(0x42c592c,b'normal\0'),(0x42d0080,b'red\0')]:
        offset=pe.offset(address)
        if pe.data[offset:offset+len(expected)]!=expected:
            raise ValueError(f'Unexpected variant name at {address:#x}')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x51ae148))[0]!=pe.base+0x2eadda0:
        raise ValueError('Unexpected sand_type serializer')
    named_surface_types = [
        ('hardened_clay',0x42c87a0,0x4e27570,0x706c26,0x706c75,0x2c8c218,0x2cc7e00,0x2c8c3a9,0x53fdf38,3),
        ('stained_hardened_clay',0x42cb420,0x4e2c070,0x711cf6,0x711d45,0x2c8a9f4,0x2cf5b80,0x2c8aba1,0x53fdef0,3),
        ('basalt',0x42c5eb0,0x4e22e60,0x6fc3b6,0x6fc405,0x2ca1753,0x2cfd6f0,0x2ca18d3,0x53fe878,3),
        ('blackstone',0x42c6250,0x4e233d0,0x6fd096,0x6fd0e5,0x2ca5398,0x2cc7e00,0x2ca54e0,0x53fe9c8,3),
        ('soul_soil',0x42cb180,0x4e2bc20,0x7112e6,0x711335,0x2ca1ac2,0x2cc7e00,0x2ca1bd1,0x53fe888,15),
        # name,string,hashed-name,name load,hash store,registration,wrapper,assignment,handle,kind
        ('grass',0x42c8638,0x4e271e0,0x7063e7,0x706425,0x2c7973d,0x2ccb140,0x2c7987c,0x53fd970,1),
        ('dirt',0x42c7978,0x4e25c80,0x70313a,0x703175,0x2c798b7,0x2ccb710,0x2c79a4c,0x53fd978,1),
        ('mycelium',0x42c9840,0x4e291f0,0x70af86,0x70afd5,0x2c84cce,0x2ce7ce0,0x2c84df3,0x53fdd08,1),
        ('snow',0x42cb170,0x4e2bad0,0x710fea,0x711025,0x2c81b43,0x2cdf4e0,0x2c81c49,0x53fdc08,22),
        ('packed_ice',0x42c9dc8,0x4e29ac0,0x70c416,0x70c465,0x2c8c5c8,0x2cdef20,0x2c8c6ce,0x53fdf40,20),
        ('crimson_nylium',0x42c71c8,0x4e24f00,0x701186,0x7011d5,0x2ca1489,0x2d17300,0x2ca15b4,0x53fe868,3),
        ('warped_nylium',0x42cbdc8,0x4e2d0f0,0x714426,0x714475,0x2ca15e1,0x2d17300,0x2ca170c,0x53fe870,3),
    ]
    for name,string,hashed,load,store,registration,wrapper,assignment,handle,kind in named_surface_types:
        expected=('minecraft:'+name).encode()+b'\0';offset=pe.offset(string)
        if pe.data[offset:offset+len(expected)]!=expected:
            raise ValueError(f'Unexpected name for {name}')
        checks.extend([
            (load,rf'lea\s+r(?:bx|dx),.*# {pe.base+string:#x}'),
            (store,rf'mov\s+QWORD PTR .*rax.*# {pe.base+hashed:#x}'),
            (registration,rf'lea\s+rcx,.*# {pe.base+hashed:#x}'),
            (registration+7,rf'call\s+{pe.base+wrapper:#x}'),
            (assignment,rf'lea\s+rcx,.*# {pe.base+handle:#x}'),
            (assignment+7,r'call\s+0x140f1ac70'),
        ])
    for load,register,offset,forward,call in [
        (0x2ccb822,'rax',8,0x2ccb826,0x2ccb833),
        (0x2ce7df2,'rax',8,0x2ce7df6,0x2ce7e03),
        (0x2d17412,'rax',0x18,0x2d17416,0x2d17423),
        (0x2e019ad,'r9',8,0x2e019b1,0x2e019bd),
        (0x2cdf5f2,'rax',0xb0,0x2cdf5f9,0x2cdf606),
        (0x2cccfd2,'rax',0x18,0x2cccfd6,0x2cccfe3),
    ]:
        checks.extend([
            (load,rf'mov\s+rax,QWORD PTR \[{register}\+{offset:#x}\]'),
            (forward,r'mov\s+r9,rax'),
            (call,r'call\s+0x142d519a0'),
        ])
    checks.extend([
        (0x2c8c1eb,r'mov\s+ecx,0x3'),(0x2c8c1f0,r'call\s+0x142c57370'),
        (0x2c8a9c7,r'mov\s+ecx,0x3'),(0x2c8a9cc,r'call\s+0x142c57370'),
        (0x2cf5bb2,r'mov\s+r14,r8'),(0x2cf5c70,r'mov\s+r9,r14'),
        (0x2cf5c7d,r'call\s+0x142d519a0'),
        (0x2ca1726,r'mov\s+ecx,0x3'),(0x2ca172b,r'call\s+0x142c57370'),
        (0x2ca536b,r'mov\s+ecx,0x3'),(0x2ca5370,r'call\s+0x142c57370'),
        (0x2ca1a95,r'mov\s+ecx,0xf'),(0x2ca1a9a,r'call\s+0x142c57370'),
        (0x2cc7e32,r'mov\s+r14,r8'),(0x2cfd722,r'mov\s+r14,r8'),
        (0x2cc7ef0,r'mov\s+r9,r14'),(0x2cc7efd,r'call\s+0x142d519a0'),
        (0x2cfd7e0,r'mov\s+r9,r14'),(0x2cfd7ed,r'call\s+0x142d519a0'),
        (0x2ccb237,r'call\s+0x142e01970'),
        (0x2c57bda,r'mov\s+DWORD PTR \[rbp-0x20\],0x16'),
        (0x2c57be5,r'call\s+0x142c5ca50'),
        (0x2c5ca90,r'mov\s+eax,DWORD PTR \[rdi\]'),
        (0x2c5ca92,r'mov\s+DWORD PTR \[rbx\],eax'),
        (0x2c5ca9b,r'mov\s+BYTE PTR \[rbx\+0x8\],0x0'),
        (0x2c5cac4,r'call\s+0x142c573a0'),
        (0x2c8197d,r'mov\s+BYTE PTR \[rsp\+0x5b\],0x0'),
        (0x2c8198d,r'lea\s+r8,\[rsp\+0x5b\]'),
        (0x2c8c5a5,r'mov\s+BYTE PTR \[rsp\+0x84\],0x1'),
        (0x2c8c5b8,r'lea\s+r8,\[rsp\+0x84\]'),
        (0x2cdef4a,r'mov\s+r15,r8'),
        (0x2cdf008,r'movzx\s+r9d,BYTE PTR \[r15\]'),
        (0x2cdf016,r'call\s+0x142e07080'),
        (0x2e07099,r'movzx\s+edi,r9b'),
        (0x2e070b1,r'lea\s+ecx,\[rdi\+0x13\]'),
        (0x2e070c5,r'mov\s+rax,QWORD PTR \[r9\+rcx\*8\]'),
        (0x2e070c9,r'mov\s+r9,rax'),
        (0x2e070d5,r'call\s+0x142d519a0'),
    ])
    checks.extend([
        # State table starts at raw state bits0; its first element is default.
        (0x2c69bd7,r'call\s+0x142d51760'),
        (0x2c69be6,r'call\s+QWORD PTR \[rax\+0x4c8\]'),
        # Both dirt and stained-clay post-table hooks only set friction.
        (0x2d52b90,r'xorps\s+xmm0,xmm0'),
        (0x2d52b93,r'comiss\s+xmm0,DWORD PTR \[rcx\+0x118\]'),
        (0x2d52ba6,r'mov\s+DWORD PTR \[rcx\+0x118\],edx'),
        (0x2d52bac,r'mov\s+rax,rcx'),
        (0x2d52baf,r'ret'),
        (0x2d517d9,r'xor\s+r13d,r13d'),
        (0x2d517dc,r'mov\s+edi,r13d'),
        (0x2d518cb,r'movzx\s+edx,di'),
        (0x2d518d1,r'call\s+0x142d4ccd0'),
        (0x2d4ccec,r'mov\s+WORD PTR \[rcx\+0x8\],dx'),
        (0x2d5190c,r'mov\s+ecx,edi'),
        (0x2d51915,r'lea\s+rdx,\[rax\+rcx\*8\]'),
        (0x2d51929,r'mov\s+QWORD PTR \[rdx\],rsi'),
        (0x2d5195c,r'mov\s+rax,QWORD PTR \[rbp\+0x2a0\]'),
        (0x2d51963,r'mov\s+rcx,QWORD PTR \[rax\]'),
        (0x2d51966,r'mov\s+QWORD PTR \[rbp\+0x2b8\],rcx'),
        (0x2d56a10,r'mov\s+rax,QWORD PTR \[rcx\+0x2b8\]'),
    ])
    for table in (0x51bd0f0,0x51edc38):
        if struct.unpack_from('<Q',pe.data,pe.offset(table+0x4c8))[0]!=pe.base+0x2d52b90:
            raise ValueError('Clay/dirt post-table hook changed')
    for address, pattern in checks:
        assembly = disassemble(pe, objdump, address, address+12)
        instruction = next((line.split('\t')[-1].strip() for line in assembly.splitlines()
                            if re.match(rf'\s*{pe.base+address:x}:', line)), '')
        if not re.fullmatch(pattern, instruction):
            raise ValueError(f'{address:#x}: unexpected instruction {instruction!r}')
    assembly = disassemble(pe, objdump, *pe.function(0x2c57420))
    parts = re.split(r'call\s+0x142c573a0', assembly)
    flags = []
    for slot, part in enumerate(parts[:22]):
        kind = r'mov\s+DWORD PTR \[rax\],edi' if slot == 0 else (
            rf'mov\s+DWORD PTR \[rax\],{slot:#x}(?![0-9a-f])')
        if not re.search(kind, part):
            raise ValueError(f'Material table kind/order differs at slot {slot}')
        expected = int(slot in (5, 6))
        flag = r'dil' if slot == 0 else hex(expected)
        if not re.search(rf'mov\s+BYTE PTR \[rax\+0x8\],{flag}(?![0-9a-f])', part):
            raise ValueError(f'Material table flag differs at slot {slot}')
        flags.append(expected)
    if len(parts) < 23 or not re.search(r'xor\s+edi,edi', parts[0]):
        raise ValueError('Material initializer structure differs')
    return {'instruction_checks': len(checks), 'initial_material_slots_checked': 22,
            'above_gap_flags': flags,
            'block_materials': {'minecraft:sand': 15, 'minecraft:gravel': 15,
                                'minecraft:netherrack': 3, 'minecraft:stone': 3,
                                'minecraft:deepslate': 3, 'minecraft:copper_ore': 3,
                                'minecraft:deepslate_iron_ore': 3, 'minecraft:raw_iron_block': 3,
                                'minecraft:raw_copper_block': 3, 'minecraft:tuff': 3,
                                'minecraft:water': 5, 'minecraft:flowing_water': 5,
                                'minecraft:lava': 6, 'minecraft:flowing_lava': 6, 'minecraft:air': 0},
            'asset_surface_types': {r[0]: {'handle':hex(r[-2]),'kind':r[-1]} for r in named_surface_types},
            'initial_table_default_bits':0, 'ice_material_kind':19, 'all_block_materials_proven': False, 'sand_type': {'property_id': 67, 'normal': 0, 'red': 1}}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    parser.add_argument('--objdump', default='objdump')
    args = parser.parse_args()
    print(json.dumps(audit(NativePE(args.exe), args.objdump), indent=2))
