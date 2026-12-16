"""Compare 1.19 surface climate slices with the decoded 1.18 factory.

Usage: python this_script.py <1.18.30.4 exe> <1.19.0.5 exe>
This checks dispatch order and slice intervals, not helper behavior, biome
registry contents, the full classifier, or climate-noise compatibility.
"""
import struct
import sys
from pathlib import Path
import bedrock_native_probe as probe

old = probe.NativePE(Path(sys.argv[1]))
probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
new = probe.NativePE(Path(sys.argv[2]))

old_ranges = [0x440d270,0x440d280,0x440d290,0x440d2a0,0x440d2b0,
              0x440d2d0,0x440a920,0x440a930,0x440a940,0x440a950,
              0x440a960,0x440a980,0x440a9a0]
new_ranges = [0x3863420,0x3863430,0x3863440,0x3863450,0x3863460,
              0x3863480,0x38609e0,0x38609f0,0x3860a00,0x3860a10,
              0x3860a20,0x3860a40,0x3860a60]
calls = [0x2a8f28f,0x2a8f2b5,0x2a8f2db,0x2a8f301,0x2a8f327,
         0x2a8f34d,0x2a8f373,0x2a8f399,0x2a8f3bf,0x2a8f3e5,
         0x2a8f40b,0x2a8f431,0x2a8f457]
targets = [0x2ba66d0,0x2ba6ef0,0x2ba74e0,0x2ba6ef0,0x2ba66d0,
           0x2ba7a00,0x2ba80d0,0x2ba7a00,0x2ba66d0,0x2ba6ef0,
           0x2ba74e0,0x2ba6ef0,0x2ba66d0]
loads = [0x2a8f26e + 0x26*i for i in range(13)]

def interval(pe, rva):
    return struct.unpack_from("<qq", pe.data, pe.offset(rva))

for old_rva,new_rva,load,call,target in zip(old_ranges,new_ranges,loads,calls,targets):
    assert interval(old,old_rva) == interval(new,new_rva), hex(new_rva)
    raw=new.data[new.offset(load):new.offset(load)+8]
    assert raw[:4]==bytes.fromhex("66 0f 6f 05")
    assert load+8+struct.unpack_from("<i",raw,4)[0]==new_rva
    raw=new.data[new.offset(call):new.offset(call)+5]
    assert raw[0]==0xe8 and call+5+struct.unpack_from("<i",raw,1)[0]==target
print("1.19 factory uses the same 13 climate slices and dispatch pattern as 1.18")
