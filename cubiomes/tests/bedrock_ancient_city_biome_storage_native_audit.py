"""Audit the 1.19 biome-volume lattice used by ancient-city observations.

Usage: python this_script.py <1.18.30.4 exe> <1.19.0.5 exe>
Static instruction checks only; biome source/cache parity remains unverified.
"""
import re
import struct
import subprocess
import sys
from pathlib import Path
import bedrock_native_probe as probe

old=probe.NativePE(Path(sys.argv[1]))
probe.EXPECTED_SHA256="7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
new=probe.NativePE(Path(sys.argv[2]))


def at(address, expected):
    assert new.data[new.offset(address):new.offset(address)+len(expected)]==expected,hex(address)


def disassemble(pe, start):
    begin,end=pe.function(start)
    assert begin==start
    output=subprocess.check_output(["objdump","-d","-Mintel",
        f"--start-address={pe.base+begin}",f"--stop-address={pe.base+end}",
        str(pe.path)],text=True)
    rows=[]
    for line in output.splitlines():
        match=re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*(.*)",line)
        if match and match[3].strip():
            rows.append((int(match[1],16)-pe.base-begin,bytes.fromhex(match[2]),match[3]))
    return end-begin,rows


# The 1.19 LevelChunk storage dispatcher maps dimensionless tag 0x2b to a
# 512-byte read into the same +0xa68 height array used by the mineshaft height
# predicate. This is a loader path, not proof that raw SST values are current
# or that placement-time values match the saved values.
at(0x21c365c,bytes.fromhex('8d 42 d5 83 f8 4b'))
index=new.data[new.offset(0x21c3b80)]
assert struct.unpack_from('<I',new.data,new.offset(0x21c3b2c+index*4))[0]==0x21c3685
at(0x21c368c,bytes.fromhex('48 8d b7 68 0a 00 00 41 b8 00 02 00 00 48 8b d6'))


# The modern source's +8 provider method uses the Level seed low word, an
# eight-block lattice, the same jitter hash/LCG, and the corner selector.
assert struct.unpack_from("<Q",new.data,new.offset(0x3f84e98+8))[0]-new.base==0x296ca80
at(0x296cb73,bytes.fromhex("48 8b 4e 50 48 8b 01 ff 90 68 03 00 00 8b c0 48 89 45 c0"))
at(0x296ccac,bytes.fromhex("c1 f9 03"))
at(0x296ccb2,bytes.fromhex("c1 f8 03 69 c0 0f c2 2f 00"))
at(0x296ccc1,bytes.fromhex("48 69 c8 f5 ff eb 06 4c 33 c1"))
at(0x296ccf2,bytes.fromhex("e8 99 46 24 00"))
at(0x296cda3,bytes.fromhex("c1 f8 03 48 63 c8 48 33 4d b8"))
at(0x296cdad,bytes.fromhex("48 69 d1 25 b8 85 02 48 83 c2 0b 48 0f af d1 48 c1 fa 10 48 33 55 c0"))
at(0x296cdc4,bytes.fromhex("49 ba 6d e6 ec de 05 00 00 00"))
at(0x296cdd1,bytes.fromhex("49 0f af d2 48 83 c2 0b"))
at(0x296cdf4,bytes.fromhex("f3 0f 59 d6 f3 0f 5c d7"))
at(0x296cdfc,bytes.fromhex("49 0f af d2 48 83 c2 0b"))
at(0x296ce1d,bytes.fromhex("49 0f af d2 48 83 c2 0b"))
at(0x296cfc8,bytes.fromhex("e8 53 d7 c7 ff"))
at(0x2bb1470,bytes.fromhex("e8 8b 11 09 00"))
at(0x2bb148c,bytes.fromhex("e8 2f 44 f3 ff"))
at(0x2bb14aa,bytes.fromhex("e8 81 e7 d7 ff"))
assert struct.unpack_from("<f",new.data,new.offset(0x385e8f0))[0] == struct.unpack_from("<f",old.data,old.offset(0x4408838))[0]
assert struct.unpack_from("<f",new.data,new.offset(0x385ef5c))[0] == struct.unpack_from("<f",old.data,old.offset(0x4408eac))[0]

# Corner selection instructions match the independently modeled 1.18 helper
# after relocation. Check any directly loaded constants as well.
sa,a=disassemble(old,0x2edd9c0)
sb,b=disassemble(new,0x25ea720)
assert sa==sb and len(a)==len(b)
for (pa,ba,ia),(pb,bb,ib) in zip(a,b):
    assert pa==pb and len(ba)==len(bb)
    if ba!=bb:
        assert "rip" in ia and "rip" in ib and ba[:-4]==bb[:-4],(pa,ia,ib)
    if "rip" in ia and not ia.startswith("lea"):
        ma=re.search(r"#\s*0x([0-9a-f]+)",ia)
        mb=re.search(r"#\s*0x([0-9a-f]+)",ib)
        if ma and mb:
            width=next((n for name,n in (("XMMWORD PTR",16),("QWORD PTR",8),
                ("DWORD PTR",4),("WORD PTR",2),("BYTE PTR",1)) if name in ia),None)
            if width:
                oa=old.offset(int(ma[1],16)-old.base)
                ob=new.offset(int(mb[1],16)-new.base)
                assert old.data[oa:oa+width]==new.data[ob:ob+width]
print("1.19 ancient-city biome-volume lattice audit passed")
