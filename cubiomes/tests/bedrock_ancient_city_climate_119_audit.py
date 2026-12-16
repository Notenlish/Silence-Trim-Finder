"""Compare pinned 1.18/1.19 native climate routines without executing them.

Usage: python this_script.py <1.18.30.4 exe> <1.19.0.5 exe>
Relocated RIP/call displacements are ignored. Directly loaded constants are
compared at their operand width. Matching instruction sequences do not prove
uninspected callees, dynamic state, biome classification or game parity.
"""
import re
import subprocess
import sys
from pathlib import Path
import bedrock_native_probe as probe

old = probe.NativePE(Path(sys.argv[1]))
probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
new = probe.NativePE(Path(sys.argv[2]))


def disassemble(pe, start, explicit_end=None):
    begin,end=(start,explicit_end) if explicit_end is not None else pe.function(start)
    if begin!=start:
        raise ValueError(f"not a function start: {start:#x}")
    output=subprocess.check_output(["objdump","-d","-Mintel",
        f"--start-address={pe.base+begin}",f"--stop-address={pe.base+end}",
        str(pe.path)],text=True)
    instructions=[]
    for line in output.splitlines():
        match=re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*(.*)",line)
        if match and match[3].strip():
            instructions.append((int(match[1],16)-pe.base-begin,
                                 bytes.fromhex(match[2]),match[3]))
    return end-begin,instructions


def compare_functions(old_rva,new_rva,compare_data=False,extent=None):
    old_size,a=disassemble(old,old_rva,old_rva+extent if extent else None)
    new_size,b=disassemble(new,new_rva,new_rva+extent if extent else None)
    assert old_size==new_size and len(a)==len(b),(hex(old_rva),hex(new_rva))
    for left,right in zip(a,b):
        pos,code,asm=left
        other_pos,other_code,other_asm=right
        assert pos==other_pos and len(code)==len(other_code),(hex(old_rva),pos)
        if code!=other_code:
            relocated=(("rip" in asm and "rip" in other_asm) or
                       (asm.startswith("call") and other_asm.startswith("call")))
            assert relocated and code[:-4]==other_code[:-4],(hex(old_rva),pos,asm,other_asm)
        if compare_data and "rip" in asm and not asm.startswith(("call","lea")):
            m=re.search(r"#\s*0x([0-9a-f]+)",asm)
            n=re.search(r"#\s*0x([0-9a-f]+)",other_asm)
            if not (m and n):
                continue
            width=next((size for label,size in [("XMMWORD PTR",16),("QWORD PTR",8),
                ("DWORD PTR",4),("WORD PTR",2),("BYTE PTR",1)] if label in asm),None)
            if width is None:
                continue
            old_ref=int(m[1],16)-old.base
            new_ref=int(n[1],16)-new.base
            old_at,new_at=old.offset(old_ref),new.offset(new_ref)
            assert old.data[old_at:old_at+width]==new.data[new_at:new_at+width],(hex(old_rva),pos,asm)


# Constructor and point sampler, plus major directly called noise helpers.
for left,right in [(0x33abd10,0x2ae3e40),(0x33ad410,0x2ae5540),
                   (0x32198d0,0x2936580),(0x30532f0,0x275c7c0),
                   (0x3053e70,0x275d340),(0x324b610,0x2968a90),
                   (0x3055490,0x275e9b0),(0x33acf00,0x2ae5030),
                   (0x3053db0,0x275d280),(0x32183d0,0x2935080),
                   (0x3213280,0x292ff30),(0x3214570,0x2931220),
                   (0x3216220,0x2932ed0),(0x32174a0,0x2934150)]:
    compare_functions(left,right,compare_data=left in
        (0x33abd10,0x33ad410,0x3213280,0x3214570,0x3216220,0x32174a0))
compare_functions(0x3214510,0x29311c0,compare_data=True,extent=0x60)

# Named streams are data dependencies of the constructor.
for name in (b"temperature",b"vegetation",b"continentalness",b"erosion",b"ridge",b"offset"):
    literal=b"minecraft:"+name+b"\0"
    assert literal in old.data and literal in new.data,name
print("Pinned 1.18/1.19 climate constructor, sampler and major helpers match after relocation")
