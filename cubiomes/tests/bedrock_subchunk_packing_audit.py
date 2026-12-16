"""Read-only pinned storage dispatch and packed-word instruction audit."""
import argparse
import json
import re
import struct
from bedrock_native_probe import NativePE
from bedrock_surface_rng_audit import disassemble


def audit(pe,objdump):
    constructors={0:0x2b51aa0,1:0x2b4eb60,2:0x2b4e690,3:0x2b4e190,
                  4:0x2b4dc50,5:0x2b4d740,6:0x2b4d230,8:0x2b4cd20,16:0x2b4c820}
    for bits,target in constructors.items():
        slot=pe.data[pe.offset(0x2b38f00+bits)]
        case=struct.unpack_from('<I',pe.data,pe.offset(0x2b38ed4+slot*4))[0]
        body=disassemble(pe,objdump,case,case+175)
        if not re.search(rf'call\s+{pe.base+target:#x}',body):
            raise ValueError(f'Unexpected constructor for width {bits}')
    checks=[
        (0x2b4e368,r'movabs\s+r12,0xcccccccccccccccd'),
        (0x2b4e3c6,r'shr\s+rdx,0x3'),
        (0x2b4e3ce,r'add\s+rax,rax'),
        (0x2b4e3d1,r'sub\s+rcx,rax'),
        (0x2b4e3d4,r'lea\s+rcx,\[rcx\+rcx\*2\]'),
        (0x2b4e3e4,r'and\s+r8d,0x7'),
        (0x2b4e3f5,r'and\s+eax,DWORD PTR \[r15\+rdx\*4\+0x8\]'),
        (0x2b4e3fd,r'mov\s+DWORD PTR \[r15\+rdx\*4\+0x8\],r8d'),
        (0x2b4d485,r'shr\s+rdx,0x2'),
        (0x2b4d494,r'add\s+rcx,rcx'),
        (0x2b4d4a3,r'and\s+r8d,0x3f'),
        (0x2b4ca63,r'shr\s+r8,1'),
        (0x2b4ca66,r'and\s+ecx,0x1'),
        (0x2b4ca69,r'shl\s+rcx,0x4'),
        (0x2b4ca78,r'and\s+edx,0xfff'),
        (0x2b4ca81,r'mov\s+eax,0xfff'),
        (0x2b4ca8b,r'and\s+eax,DWORD PTR \[r14\+r8\*4\+0x8\]'),
        (0x2b4ca92,r'mov\s+DWORD PTR \[r14\+r8\*4\+0x8\],edx'),
    ]
    for address,pattern in checks:
        assembly=disassemble(pe,objdump,address,address+12)
        instruction=next((line.split('\t')[-1].strip() for line in assembly.splitlines()
                          if re.match(rf'\s*{pe.base+address:x}:',line)),'')
        if not re.fullmatch(pattern,instruction):
            raise ValueError(f'{address:#x}: unexpected instruction {instruction!r}')
    return {'constructor_dispatch':{str(k):hex(v) for k,v in constructors.items()},
            'instruction_checks':len(checks),'word_bits':32,
            'width16_index_mask':'0xfff','padding_is_read_modify_write':True,
            'native_initial_padding_bytes_proven':False}


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--objdump',default='objdump')
    args=parser.parse_args()
    print(json.dumps(audit(NativePE(args.exe),args.objdump),indent=2))
