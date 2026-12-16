"""Read-only audit of the pinned terrain and surface block registry provenance.

Checks the manually traced instruction chain with objdump, never client code.
The constructor's 0x279 value is a legacy block ID, not a runtime palette ID.
"""
import argparse
import json
import re
import subprocess
from bedrock_native_probe import NativePE


def audit(pe, objdump):
    checks = [
        (0x702146, r'lea\s+rbx,.*# 0x1442c7618'),
        (0x702150, r'mov\s+edx,0x13'),
        (0x702155, r'lea\s+rcx,.*# 0x144e255c8'),
        (0x2cb1127, r'mov\s+DWORD PTR \[rsp\+0xd04\],0x279'),
        (0x2cb113a, r'lea\s+rcx,.*# 0x144e255c0'),
        (0x2cb1141, r'call\s+0x142d24e00'),
        (0x2cb12ba, r'lea\s+rcx,.*# 0x1453feca0'),
        (0x2cb12c1, r'call\s+0x140f1ac70'),
        (0x2c73336, r'lea\s+rcx,.*# 0x1453feca0'),
        (0x2c7333d, r'call\s+0x140f1aad0'),
        (0x2c73345, r'call\s+0x140cc2b00'),
        (0x2c7334d, r'call\s+0x142d56a10'),
        (0x2c73359, r'mov\s+QWORD PTR .*rax.*# 0x1453cfe60'),
        (0x3357c6a, r'mov\s+r13,QWORD PTR .*# 0x1453cfe60'),
        (0x3357f8f, r'mov\s+QWORD PTR \[rbx\+0xab8\],r13'),
        (0x2c6c23f, r'mov\s+DWORD PTR \[rbp\+0x67\],edi'),
        (0x2c6c25a, r'mov\s+eax,DWORD PTR .*# 0x144364c98'),
        (0x2c6c2cd, r'call\s+0x142cc9fa0'),
        (0x2c6c2f7, r'mov\s+QWORD PTR .*rax.*# 0x1453fd8b8'),
        (0x31dd0ab, r'mov\s+rax,QWORD PTR .*# 0x1453fd8b8'),
        (0x31dd0c7, r'mov\s+rax,QWORD PTR \[rax\+0x2b8\]'),
        (0x31dd0ce, r'mov\s+QWORD PTR .*rax.*# 0x1453cfdc8'),
        (0x7ca2be, r'movsd\s+xmm0,QWORD PTR .*# 0x1443b5810'),
        (0x7ca2dd, r'mov\s+r9d,0x7'),
        (0x7ca2e8, r'call\s+0x142eae370'),
        (0x2eae38b, r'mov\s+QWORD PTR .*rax.*# 0x1453ffd60'),
        (0x346cb50, r'lea\s+r8d,\[rsi\+0x1\]'),
        (0x346cb54, r'lea\s+rdx,.*# 0x1453ffd60'),
        (0x346cb5b, r'call\s+0x1418b9de0'),
        (0x2e94054, r'mov\s+DWORD PTR \[rsp\+0x58\],0x1'),
        (0x2e94073, r'mov\s+eax,DWORD PTR .*# 0x1443b5820'),
    ]
    checks.extend([
        (address, r'mov\s+rax,QWORD PTR \[rax\+0x2b8\]')
        for address in (0x2c6d135,0x2c6d15f,0x2c6d32d,0x2c6dcb1)
    ])
    checks.extend([
        (0x2c6ecf0, r'call\s+0x140f1aad0'),
        (0x2c6ecf8, r'call\s+0x140cc2b00'),
        (0x2c6ed00, r'call\s+0x142d56a10'),
    ])
    blocks = [
        # name, string, hashed-name, name load, name hash store,
        # constructor name load, handle assignment, handle, state load/store, state
        ('sand',0x42cad18,0x4e2b350,0x70fdda,0x70fe15,
         0x2c7abeb,0x2c7ad48,0x53fd9c0,0x2c6d119,0x2c6d13c,0x53d0fe0),
        ('gravel',0x42c8608,0x4e27240,0x7064b6,0x706505,
         0x2c7ad83,0x2c7aec4,0x53fd9c8,0x2c6d143,0x2c6d166,0x53d0ff0),
        ('sandstone',0x42cad00,0x4e2b380,0x70fe36,0x70fe85,
         0x2c7c108,0x2c7c262,0x53fda38,0x2c6d311,0x2c6d334,0x53d0cc0),
        ('ice',0x42c89d0,0x4e277e0,0x7071f9,0x707235,
         0x2c8199a,0x2c81b08,0x53fdc00,0x2c6dc95,0x2c6dcb8,0x53d13a8),
        ('red_sandstone',0x42caad8,0x4e2af60,0x70f466,0x70f4b5,
         0x2c8cdad,0x2c8cf07,0x53fdf58,0x2c6ece9,0x2c6ed09,0x53d0548),
        ('stone',0x42cb530,0x4e2c190,0x711fe7,0x712025,
         0x2c7956c,0x2c79702,0x53fd928,0x2c6cf4b,0x2c6cf6e,0x53cfdc0),
        ('flowing_water',0x42c81b8,0x4e26970,0x704fb6,0x705005,
         0x2c7a229,0x2c7a444,0x53fd9a0,0x2c6d071,0x2c6d094,0x53d1128),
        ('water',0x42cbf00,0x4e2d330,0x714997,0x7149d5,
         0x2c7a48b,0x2c7a6a6,0x53fd9a8,0x2c6d09b,0x2c6d0be,0x53d1070),
        ('flowing_lava',0x42c8108,0x4e26940,0x704f46,0x704f95,
         0x2c7a6ed,0x2c7a932,0x53fd9b0,0x2c6d0c5,0x2c6d0e8,0x53d1120),
        ('lava',0x42c8e28,0x4e28050,0x7085ea,0x708625,
         0x2c7a979,0x2c7abbe,0x53fd9b8,0x2c6d0ef,0x2c6d112,0x53d10f8),
        ('copper_ore',0x42c6eb0,0x4e24ab0,0x700756,0x7007a5,
         0x2ca8caa,0x2ca8e21,0x53feae0,0x2c729dc,0x2c729ff,0x53d0dc0),
        ('deepslate_iron_ore',0x42c76b0,0x4e257d0,0x702616,0x702665,
         0x2cb3d49,0x2cb3edc,0x53fed68,0x2c73750,0x2c73773,0x53d0ef8),
        ('raw_iron_block',0x42ca9b0,0x4e2ac90,0x70edd6,0x70ee25,
         0x2cb46ca,0x2cb485d,0x53feda8,0x2c738ca,0x2c738ed,0x53d0e38),
        ('raw_copper_block',0x42ca918,0x4e2abd0,0x70ec16,0x70ec65,
         0x2cb48b2,0x2cb4a29,0x53fedb0,0x2c738f4,0x2c73917,0x53d0ea0),
        ('tuff',0x42cba78,0x4e2cbe0,0x71385a,0x713895,
         0x2cab71b,0x2cab863,0x53fedf0,0x2c73a44,0x2c73a67,0x53d0e98),
    ]
    for name,string,hashed,load,store,ctor,assign,handle,state_load,state_store,state in blocks:
        expected = ('minecraft:'+name).encode('ascii')+b'\0'
        offset = pe.offset(string)
        if pe.data[offset:offset+len(expected)] != expected:
            raise ValueError(f'Unexpected name for {name}')
        checks.extend([
            (load, rf'lea\s+r(?:bx|dx),.*# {pe.base+string:#x}'),
            (store, rf'mov\s+QWORD PTR .*rax.*# {pe.base+hashed:#x}'),
            (ctor, rf'lea\s+rcx,.*# {pe.base+hashed:#x}'),
            (assign, rf'lea\s+rcx,.*# {pe.base+handle:#x}'),
            (state_load, rf'(?:mov\s+rax,QWORD PTR|lea\s+rcx,).*# {pe.base+handle:#x}'),
            (state_store, rf'mov\s+QWORD PTR .*rax.*# {pe.base+state:#x}'),
        ])
    special_types = [
        ('bedrock',0x42c5f10,0x4e22f20,0x6fc586,0x6fc5d5,
         0x2c7a027,0x2c7a1d4,0x53fd998),
        ('netherrack',0x42c9af8,0x4e29670,0x70ba06,0x70ba55,
         0x2c8264d,0x2c8278c,0x53fdc58),
    ]
    for name,string,hashed,load,store,ctor,assign,handle in special_types:
        expected = ('minecraft:'+name).encode('ascii')+b'\0'
        offset = pe.offset(string)
        if pe.data[offset:offset+len(expected)] != expected:
            raise ValueError(f'Unexpected special type name for {name}')
        checks.extend([
            (load, rf'lea\s+rbx,.*# {pe.base+string:#x}'),
            (store, rf'mov\s+QWORD PTR .*rax.*# {pe.base+hashed:#x}'),
            (ctor, rf'lea\s+rcx,.*# {pe.base+hashed:#x}'),
            (assign, rf'lea\s+rcx,.*# {pe.base+handle:#x}'),
        ])
    for address, pattern in checks:
        assembly = subprocess.check_output([
            objdump, '-d', '-M', 'intel',
            f'--start-address={pe.base+address:#x}',
            f'--stop-address={pe.base+address+12:#x}', str(pe.path)
        ], text=True)
        instruction = next((line.split('\t')[-1].strip()
                            for line in assembly.splitlines()
                            if re.match(rf'\s*{pe.base+address:x}:', line)), '')
        if not re.fullmatch(pattern, instruction):
            raise ValueError(f'{address:#x}: unexpected instruction {instruction!r}')
    offset = pe.offset(0x42c7618)
    if pe.data[offset:offset+20] != b'minecraft:deepslate\0':
        raise ValueError('Unexpected block name')
    for address, expected in [(0x4364c98,b'air\0'),
                              (0x43b5810,b'stone_type\0'),
                              (0x43b5820,b'granite\0')]:
        offset = pe.offset(address)
        if pe.data[offset:offset+len(expected)] != expected:
            raise ValueError(f'Unexpected name at {address:#x}')
    return {'name': 'minecraft:deepslate', 'legacy_id': 0x279,
            'registry_handle_rva': '0x53feca0',
            'default_state_global_rva': '0x53cfe60',
            'other_default_states': {hex(b[-1]): 'minecraft:'+b[0] for b in blocks},
            'air_global_rva': '0x53cfdc8',
            'positive_ore_filler': {'name':'minecraft:stone', 'stone_type':'granite'},
            'surface_special_types': {hex(t[-1]): 'minecraft:'+t[0] for t in special_types},
            'instruction_checks': len(checks), 'runtime_palette_id': None}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    parser.add_argument('--objdump', default='objdump')
    args = parser.parse_args()
    print(json.dumps(audit(NativePE(args.exe), args.objdump), indent=2))
