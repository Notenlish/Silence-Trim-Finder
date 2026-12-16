"""Read-only pinned-client audit of noise rows and modern vertical cell cap.

Does not establish dimension field values, whole-buffer initialization or
full-height Overworld parity. All addresses are decoded instruction RVAs.
"""
import argparse
import json
import re
import struct
from bedrock_native_probe import NativePE
from bedrock_surface_rng_audit import disassemble


def audit(pe,objdump):
    checks=[
        (0x32454fc,r'mov\s+rdx,QWORD PTR .*# 0x1453cfdc8'),
        (0x324550a,r'lea\s+rax,\[rdi\+0xa0000\]'),
        (0x3245521,r'mov\s+DWORD PTR \[rbp\+0x88\],0x10'),
        (0x324552b,r'mov\s+r8d,0x140'),
        (0x3245531,r'mov\s+DWORD PTR \[rbp\+0x8c\],r8d'),
        (0x3245538,r'mov\s+DWORD PTR \[rbp\+0x90\],0x10'),
        (0x3245548,r'mov\s+ecx,0x14000'),
        (0x3245559,r'mov\s+rax,rdx'),
        (0x324555c,r'rep stos QWORD PTR \[rdi\],rax'),
        (0x3355852,r'movsx\s+ecx,WORD PTR \[rax\+0xc8\]'),
        (0x33558c3,r'mov\s+DWORD PTR \[rsp\+0x20\],0x29'),
        (0x3355920,r'mov\s+DWORD PTR \[rsp\+0x20\],0x29'),
        (0x335596f,r'mov\s+DWORD PTR \[rsp\+0x20\],0x29'),
        (0x3355ca5,r'cmp\s+bl,0x29'),
        (0x3355e04,r'movsx\s+r13d,WORD PTR \[rdi\+0xc8\]'),
        (0x3355e0c,r'movzx\s+eax,WORD PTR \[rdi\+0xcc\]'),
        (0x33562f9,r'sub\s+al,r13b'),
        (0x33562fc,r'shr\s+al,0x3'),
        (0x3356393,r'imul\s+edi,eax,0x29'),
        (0x335639d,r'imul\s+r13d,eax,0x29'),
        (0x33563e1,r'lea\s+eax,\[rbx\+0x140\]'),
        (0x335640c,r'mov\s+r9b,0x28'),
        (0x335640f,r'mov\s+BYTE PTR \[rsp\+0x63\],r9b'),
        (0x3356801,r'cmp\s+bx,0x8'),
        (0x335684a,r'inc\s+r14b'),
        (0x335684d,r'cmp\s+r14b,BYTE PTR \[rsp\+0x63\]'),
    ]
    checks.extend([
        (0x32458db,r'mov\s+rdi,QWORD PTR \[rcx\+0x148\]'),
        (0x3245901,r'call\s+rdi'),
        (0x3240da6,r'call\s+0x14309ef60'),
        (0x3245b12,r'call\s+0x142b1d020'),
        (0x3245b17,r'add\s+r14w,0x10'),
        (0x3245b1c,r'add\s+rbx,0x60'),
        (0x2b1d0cd,r'call\s+0x142b2c0f0'),
        (0x2b2c15e,r'mov\s+esi,0x10'),
        (0x2b2c163,r'mov\s+r15d,0x100'),
        (0x2b2c190,r'mov\s+rdx,QWORD PTR \[rbx\]'),
        (0x2b2c1a0,r'cmp\s+QWORD PTR \[rax\],rdx'),
        (0x2b2c1e9,r'add\s+rbx,0x8'),
        (0x2b2c1f3,r'mov\s+eax,DWORD PTR \[rbp\+0x10\]'),
        (0x2b2c1f6,r'sub\s+eax,DWORD PTR \[rbp\+0x4\]'),
        (0x2b2c1fb,r'lea\s+r14,\[r14\+rax\*8\]'),
        (0x2b2c216,r'xor\s+sil,sil'),
        (0x2b2c221,r'mov\s+sil,0x1'),
        (0x2b2c22c,r'mov\s+sil,0x2'),
        (0x2b2c237,r'mov\s+sil,0x3'),
        (0x2b2c241,r'mov\s+sil,0x4'),
        (0x2b2c24c,r'mov\s+sil,0x5'),
        (0x2b2c257,r'mov\s+sil,0x6'),
        (0x2b2c25c,r'mov\s+eax,0x8'),
        (0x2b2c268,r'cmovbe\s+esi,eax'),
    ])
    if struct.unpack_from('<Q',pe.data,pe.offset(0x5241208+0x148))[0]!=pe.base+0x3240c60:
        raise ValueError('Unexpected modern slot148 callback')
    checks.extend([
        (0x3245a48,r'xor\s+ebx,ebx'),
        (0x3245a79,r'movzx\s+edx,bx'),
        (0x3245a9f,r'dec\s+r10w'),
        (0x3245aae,r'mov\s+r8,QWORD PTR .*# 0x1453cfdc8'),
        (0x3245ac4,r'cmp\s+QWORD PTR \[rdi\+rcx\*8\],r8'),
        (0x3245ac8,r'cmovne\s+dx,ax'),
        (0x3245adc,r'add\s+dx,WORD PTR \[rbp\+0x94\]'),
        (0x3245ae3,r'movsx\s+eax,dx'),
        (0x3245ae6,r'sub\s+eax,DWORD PTR \[rbp\+0x94\]'),
        (0x3245aec,r'sar\s+ax,0x4'),
        (0x3245af8,r'add\s+rdi,0x1'),
    ])
    for address,pattern in checks:
        assembly=disassemble(pe,objdump,address,address+12)
        instruction=next((line.split('\t')[-1].strip() for line in assembly.splitlines()
                          if re.match(rf'\s*{pe.base+address:x}:',line)),'')
        if not re.fullmatch(pattern,instruction):
            raise ValueError(f'{address:#x}: unexpected instruction {instruction!r}')
    return {'instruction_checks':len(checks),'noise_row_stride':41,
            'modern_initial_vertical_cell_cap':40,'blocks_per_vertical_cell':8,
            'model_field_span':320,'temporary_buffer_dimensions':[16,320,16],
            'temporary_buffer_initial_state':'air','subchunk_transfer_rva':'0x2b1d020','palette_builder_rva':'0x2b2c0f0',
            'palette_bit_widths':[0,1,2,3,4,5,6,8,16],
            'dimension_field_values_proven':False,
            'whole_dimension_buffer_fill_proven':False}


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--objdump',default='objdump')
    args=parser.parse_args()
    print(json.dumps(audit(NativePE(args.exe),args.objdump),indent=2))
