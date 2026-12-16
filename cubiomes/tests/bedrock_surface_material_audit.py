"""Audit native JSON surface field -> component record -> packed slot wiring.

Only disassembly and pinned PE data are read. Does not execute game code.
"""
import argparse
import json
import re
import struct
from bedrock_native_probe import NativePE
from bedrock_surface_rng_audit import disassemble


def audit(pe,objdump):
    rows=[
        ('top_material',0x43c2560,0x2fbcca0,0x51d4d40,0x2fc8db0,0),
        ('mid_material',0x43c2588,0x2fbcd50,0x51d4d70,0x2fc8d40,0x70),
        ('sea_floor_material',0x43c2570,0x2fbce00,0x51d4ce0,0x2fc8cd0,0xe0),
        ('foundation_material',0x43c2440,0x2fbceb0,0x51d4d10,0x2fc8c60,0x150),
        ('sea_material',0x43c2430,0x2fbcf60,0x51d4e00,0x2fc8bf0,0x1c0)]
    assembly=lambda fn:disassemble(pe,objdump,*pe.function(fn))
    schema=assembly(0x2fa8310);pack=assembly(0x2fa6340)
    for i,(name,string,ctor,vtable,invoke,offset) in enumerate(rows):
        raw=name.encode()+b'\0';at=pe.offset(string)
        if pe.data[at:at+len(raw)]!=raw: raise ValueError(f'Wrong field name: {name}')
        if not re.search(rf'call\s+{pe.base+ctor:#x}[\s\S]{{0,2400}}?# {pe.base+string:#x}',schema):
            raise ValueError(f'Field adapter registration differs: {name}')
        if f'# {pe.base+vtable:#x}' not in assembly(ctor): raise ValueError('Adapter vtable differs')
        if struct.unpack_from('<Q',pe.data,pe.offset(vtable+16))[0]!=pe.base+invoke:
            raise ValueError('Adapter invocation differs')
        body=assembly(invoke)
        address=(rf'lea\s+rcx,\[rax\+{offset:#x}\]' if offset else r'mov\s+rcx,rax')
        if not re.search(address,body) or not re.search(r'call\s+0x142ba8640',body):
            raise ValueError(f'Material record offset differs: {name}')
        if not re.search(rf'mov\s+rax,QWORD PTR \[rbx\+{offset+0x60:#x}\]',pack):
            raise ValueError(f'Material state pointer differs: {name}')
        target=r'\[rsi\]' if not i else rf'\[rsi\+{i*8:#x}\]'
        if not re.search(rf'mov\s+QWORD PTR {target},rax',pack):
            raise ValueError(f'Packed slot differs: {name}')
    if not re.search(r'mov\s+eax,DWORD PTR \[rbx\+0x230\]',pack) or not re.search(
            r'mov\s+DWORD PTR \[rsi\+0x28\],eax',pack):
        raise ValueError('Packed sea-floor depth differs')
    return {'material_record_offsets':{r[0]:hex(r[-1]) for r in rows},
            'packed_slots':[r[0] for r in rows], 'depth_component_offset':'0x230',
            'depth_packed_offset':'0x28','runtime_state_id_mapping_proven':False}


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--objdump',default='objdump')
    args=parser.parse_args()
    print(json.dumps(audit(NativePE(args.exe),args.objdump),indent=2))
