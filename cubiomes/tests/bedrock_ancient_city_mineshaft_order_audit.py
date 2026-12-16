"""Audit the 1.19 structure order relevant to ancient-city chest RNG.

Usage: python this_script.py <1.18.30.4 exe> <1.19.0.5 exe>
Static inspection only; it does not prove a particular mineshaft exists,
that its 1.19 pieces match the 1.18 model, or their population draw counts.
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
    actual=new.data[new.offset(address):new.offset(address)+len(expected)]
    assert actual==expected,hex(address)


def instructions(pe, start):
    begin,end=pe.function(start)
    assert begin==start
    output=subprocess.check_output(["objdump","-d","-Mintel",
        f"--start-address={pe.base+begin}",f"--stop-address={pe.base+end}",
        str(pe.path)],text=True)
    result=[]
    for line in output.splitlines():
        match=re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} )+)\s*(.*)",line)
        if match and match[3].strip():
            result.append((int(match[1],16)-pe.base-begin,bytes.fromhex(match[2]),match[3]))
    return end-begin,result


# The 1.19 mineshaft eligibility method has the same instructions and numeric
# threshold as the decoded 1.18 method, allowing for relocations only.
size_a,a=instructions(old,0x337f110)
size_b,b=instructions(new,0x2ab7160)
assert size_a==size_b and len(a)==len(b)
for (pa,ba,ia),(pb,bb,ib) in zip(a,b):
    assert pa==pb and len(ba)==len(bb)
    if ba!=bb:
        assert ((ia.startswith("call") and ib.startswith("call")) or
                ("rip" in ia and "rip" in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
assert struct.unpack_from("<f",new.data,new.offset(0x385ea1c))[0] == struct.unpack_from("<f",old.data,old.offset(0x440896c))[0]
assert struct.unpack_from("<Q",new.data,new.offset(0x3f65490+0x28))[0]-new.base==0x2ab7160

# A structure-search dispatcher obtains a 64-bit property through
# slot +0x368 on its source argument's +0xc8 object and passes its low word
# to the start's +0x28 method. This is the same getter slot used by structure
# population; the concrete source object is not established by this check.
assert struct.unpack_from('<Q',new.data,new.offset(0x3f65490+0x18))[0]-new.base==0x251dc30
at(0x251dc90,bytes.fromhex('48 8b 8a c8 00 00 00 48 8b 01 ff 90 68 03 00 00 89 44 24 44'))
at(0x251dd9e,bytes.fromhex('8b 4c 24 44 89 4c 24 20'))
at(0x251ddb5,bytes.fromhex('49 8b cc ff 50 28'))
# A separate structure-search path also reads +0x368 from its first
# argument's +0xc8 source and forwards the same low word to the start check.
# Its preceding coordinate-seeded RNG is distinct from the RNG object passed
# into the check, which reseeds itself in the audited mineshaft method.
at(0x251df25,bytes.fromhex('48 8b 89 c8 00 00 00 48 8b 01 ff 90 68 03 00 00 8b f8 89 44 24 64'))
at(0x251e250,bytes.fromhex('89 7c 24 20 4c 8d 4d b0 4c 8d 85 e0 09 00 00'))
at(0x251e263,bytes.fromhex('49 8b ca ff 50 28'))
# The structure start factory checks eligibility using its +0x28 method and
# then, if successful and still absent from the start map, invokes +0x30 to
# construct the start. The check receives the source's +0x368 getter result
# as a 32-bit argument; both methods receive the same RNG object in r12.
# This pins the handoff but does not establish the concrete source class or
# rule out side effects in intervening callees.
at(0x251cce3,bytes.fromhex('4d 8b e0 4c 8b fa 4c 8b f1'))
at(0x251cd36,bytes.fromhex('49 8b 06 48 8b 58 28 49 8b 8f c8 00 00 00 48 8b 01 ff 90 68 03 00 00'))
at(0x251cd5c,bytes.fromhex('89 44 24 20 4c 8b ce 4d 8b c4 49 8b d5 49 8b ce ff d3'))
at(0x251cdb3,bytes.fromhex('4c 89 64 24 20 4d 8b cd 4d 8b c7 48 8d 54 24 40 49 8b ce ff 50 30'))
# Modern generation passes generator +0x18 as the factory's source context.
# Its base constructor stores the original argument there, while +0x10 gets
# argument +0xc8; hence factory's context +0xc8 and population's +0x10 are
# the same pointer, although its concrete vtable is not established.
at(0x29629ea,bytes.fromhex('49 8b 54 24 18 49 8b cc e8 09 6f 87 ff'))
at(0x21d9940,bytes.fromhex('48 8b 0b 4c 8b cd 4d 8b c6 48 89 7c 24 20 49 8b d7 e8 4a 37 34 00'))
at(0x251d0d5,bytes.fromhex('4d 8b f8 4c 8b ea'))
at(0x251d418,bytes.fromhex('49 8b d5 49 8b ce e8 9d f8 ff ff'))
at(0x21d9644,bytes.fromhex('48 8b 82 c8 00 00 00 eb 02 33 c0 48 89 41 10 48 89 51 18'))
# The overworld dimension's constructor passes its incoming provider into the
# base dimension constructor, which stores it at +0xc8. Its generator
# factory passes that same dimension as the constructor's context argument.
# This follows the provider one step further but does not identify its class.
at(0x28e1968,bytes.fromhex('49 8b d8 48 8b fa 48 8b f1'))
at(0x28e19d4,bytes.fromhex('48 8b d7 48 8b ce e8 81 fb 8e ff'))
at(0x21d1598,bytes.fromhex('4c 8b f2 4c 8b f9'))
at(0x21d1660,bytes.fromhex('4d 89 b7 c8 00 00 00'))
at(0x28e19e0,bytes.fromhex('48 8d 05 69 38 68 01 48 89 06'))
assert struct.unpack_from('<Q',new.data,new.offset(0x3f65250+0x20))[0]-new.base==0x28e1bb0
at(0x28e1bd8,bytes.fromhex('4c 8b e1'))
at(0x28e1f9b,bytes.fromhex('49 8b d4 48 8b cf e8 3a a7 1a 00'))
# The local RNG passed to that method has the standard 1.19 methods for raw
# modulo, 31-bit draws, and floats. This pins the vtable as well as the
# opcode patterns; it does not identify the dispatcher's source object.
at(0x251dd0b,bytes.fromhex('48 8d 0d 1e 33 81 01 48 89 8c 24 90 00 00 00'))
for slot,target in ((8,0x1a57d0),(16,0x1a57a0),(40,0x1a5750)):
    assert struct.unpack_from('<Q',new.data,new.offset(0x3d31030+slot))[0]-new.base==target
at(0x1a57a4,bytes.fromhex('e8 27 04 00 00 d1 e8'))
at(0x1a57e2,bytes.fromhex('e8 e9 03 00 00 33 d2 41 f7 f2 8b c2'))
at(0x1a5754,bytes.fromhex('e8 77 04 00 00 0f 57 c0 8b c8'))

# The mineshaft start constructor also matches instruction-by-instruction,
# except for five explicitly shifted generator-field offsets. Relocated calls
# are not followed here, so this alone does not establish 1.19 layout parity.
size_a,a=instructions(old,0x337f280)
size_b,b=instructions(new,0x2ab72d0)
assert size_a==size_b and len(a)==len(b)
shifted={0x276:("mov    rcx,QWORD PTR [r15+0xc0]","mov    rcx,QWORD PTR [r15+0xc8]"),
         0x298:("movzx  edx,WORD PTR [r15+0xcc]","movzx  edx,WORD PTR [r15+0xd4]"),
         0x2bc:("movsx  ebp,WORD PTR [r15+0xcc]","movsx  ebp,WORD PTR [r15+0xd4]"),
         0x2ff:("movsx  r10d,WORD PTR [r15+0xcc]","movsx  r10d,WORD PTR [r15+0xd4]"),
         0x30b:("movzx  eax,WORD PTR [r15+0xc8]","movzx  eax,WORD PTR [r15+0xd0]")}
seen=set()
for (pa,ba,ia),(pb,bb,ib) in zip(a,b):
    assert pa==pb and len(ba)==len(bb)
    if ba!=bb:
        if pa in shifted:
            assert (ia,ib)==shifted[pa]
            seen.add(pa)
        else:
            assert ((ia.startswith("call") and ib.startswith("call")) or
                    ("rip" in ia and "rip" in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
assert seen==set(shifted)

# Direct constructor callees: start initialization, the initial room, and a
# height/settings helper. This checks instructions only; relocated callees
# and global runtime state require their own audits.
for old_rva,new_rva in ((0x337f770,0x2ab77c0),(0x3380210,0x2ab8260),
                        (0x337f010,0x2ab7060),(0x3380ab0,0x2ab8b00),
                        (0x3380e20,0x2ab8e70),(0x2e232a0,0x2525840),
                        (0x3381300,0x2ab9350),(0x2e23310,0x25258b0),
                        (0x2e22d10,0x25252b0),(0x3382c10,0x2abac40)):
    size_a,a=instructions(old,old_rva)
    size_b,b=instructions(new,new_rva)
    assert size_a==size_b and len(a)==len(b)
    for (pa,ba,ia),(pb,bb,ib) in zip(a,b):
        assert pa==pb and len(ba)==len(bb)
        if ba!=bb:
            assert ((ia.startswith("call") and ib.startswith("call")) or
                    ("rip" in ia and "rip" in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)

# The web/rail height predicate is unchanged except for the chunk height-map
# field moving from +0xab0 to +0xa68. The caller must supply that field value.
size_a,a=instructions(old,0x2e231c0)
size_b,b=instructions(new,0x2525760)
assert size_a==size_b and len(a)==len(b)
seen=False
for (pa,ba,ia),(pb,bb,ib) in zip(a,b):
    assert pa==pb and len(ba)==len(bb)
    if ba!=bb:
        if pa==0xa9:
            assert ba[:-3]==bb[:-3] and ba[-3:]==bytes.fromhex('b0 0a 00') and bb[-3:]==bytes.fromhex('68 0a 00')
            at(0x2525809,bytes.fromhex('66 3b 9c 48 68 0a 00 00'))
            seen=True
        else:
            assert ((ia.startswith('call') and ib.startswith('call')) or
                    ('rip' in ia and 'rip' in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
assert seen

# The support routine's single non-relocation difference changes a block-write
# vtable slot, not the explicit RNG call sites. Its roof result is supplied by
# the caller to the city-specific RNG model; block placement is not modeled.
size_a,a=instructions(old,0x3381400)
size_b,b=instructions(new,0x2ab9450)
assert size_a==size_b and len(a)==len(b)
seen=False
for (pa,ba,ia),(pb,bb,ib) in zip(a,b):
    assert pa==pb and len(ba)==len(bb)
    if ba!=bb:
        if pa==0x10d:
            assert (ia,ib)==("mov    r10,QWORD PTR [rcx+0x58]","mov    r10,QWORD PTR [rcx+0x50]")
            seen=True
        else:
            assert ((ia.startswith("call") and ib.startswith("call")) or
                    ("rip" in ia and "rip" in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
assert seen
assert struct.unpack_from("<f",new.data,new.offset(0x385ebe4))[0] == struct.unpack_from("<f",old.data,old.offset(0x4408b34))[0]

# The 1.19 rail corridor's RNG phases. The preceding liquid check, roof and
# height results, floor eligibility and their timing remain caller inputs.
# This is static evidence for the conditional RNG model, not proof of actual
# mineshaft existence, placement environment or world-to-chest parity.
for address, value in ((0x385f100,0.8),(0x385eca0,0.1),(0x385ebe4,0.05),
                       (0x385f17c,0.9),(0x385f0a0,0.7),(0x385f010,0.6)):
    assert new.data[new.offset(address):new.offset(address)+4] == struct.pack('<f',value)
for address, target in ((0x2ab999d,0x385f100),(0x2ab9ae9,0x385eca0),
                        (0x2ab9af6,0x385ebe4),(0x2ab9f03,0x385f17c),
                        (0x2ab9f0b,0x385f0a0)):
    raw=new.data[new.offset(address):new.offset(address)+9]
    prefix=5 if raw[:2]==bytes.fromhex('f3 44') else 4
    assert address+prefix+4+struct.unpack_from('<i',raw,prefix)[0]==target
at(0x2ab99b7,bytes.fromhex('49 8b 06 49 8b ce ff 50 28 0f 2f c6 77 25'))
at(0x2ab99ea,bytes.fromhex('ff c3 41 3b dd 7e c6 41 ff c7 41 83 ff 02 7e b6'))
at(0x2ab9b10,bytes.fromhex('8d 58 ff 4c 89 74 24 40 4d 8b c4 89 5c 24 28 48 8b d6 48 8b cf e8 26 f9 ff ff'))
for address in (0x2ab9b48,0x2ab9b74,0x2ab9b97,0x2ab9bba,
                0x2ab9be0,0x2ab9c03,0x2ab9c2c,0x2ab9c4f):
    raw=new.data[new.offset(address):new.offset(address)+5]
    assert raw[0]==0xe8 and address+5+struct.unpack_from('<i',raw,1)[0]==0x2ab9350
    preceding=new.data[new.offset(address-16):new.offset(address)]
    register=0x74 if address<=0x2ab9bba else 0x7c
    assert bytes((0xf3,0x0f,0x11,register,0x24,0x20)) in preceding
at(0x2ab9394,bytes.fromhex('e8 c7 c3 a6 ff 84 c0 0f 85 86 00 00 00'))
at(0x2ab93ee,bytes.fromhex('ff 50 28 0f 2f 84 24 90 00 00 00 73 27'))
at(0x2ab9eed,bytes.fromhex('80 7f 58 00 0f 84 68 03 00 00'))
at(0x2ab9f7f,bytes.fromhex('e8 dc b7 a6 ff 84 c0 74 05 0f 28 f7 eb 04 41 0f 28 f0'))
at(0x2aba054,bytes.fromhex('49 8b 06 49 8b ce ff 50 28 0f 2f c6 73 27'))
# The modern population function constructs the block source passed to the
# structure dispatcher. Its +0x10 getter returns the same global air object
# compared by the roof test when the Y is outside bounds or chunk lookup is
# null. The lookup's availability policy and timing are separate questions.
at(0x2963783,bytes.fromhex('48 8d 8d a0 01 00 00 e8 c9 d0 8f 00'))
at(0x296378f,bytes.fromhex('c6 44 24 28 01 40 88 7c 24 20'))
at(0x29637ae,bytes.fromhex('48 8d 8d a0 01 00 00 e8 76 ac 75 ff'))
at(0x20be46c,bytes.fromhex('48 8d 05 65 f4 de 01 48 89 01'))
at(0x20be480,bytes.fromhex('0f b6 84 24 a8 00 00 00 41 88 46 1c'))
assert struct.unpack_from('<Q',new.data,new.offset(0x3ead8d8+0x10))[0]-new.base==0x20c0780
at(0x20c07e5,bytes.fromhex('e8 c6 f1 ff ff 48 85 c0 74 3a'))
at(0x20c0829,bytes.fromhex('48 8b 05 e8 6e 05 02'))
at(0x2ab9473,bytes.fromhex('e8 98 fd ff ff 84 c0'))
at(0x2ab92db,bytes.fromhex('ff 50 10 4c 8b 40 10'))
at(0x2ab92e7,bytes.fromhex('48 8b 15 2a e4 65 01'))
# On a cache miss the selected lookup helper only returns the chunk when its
# +0xb9 state byte is at least 2. A cached-chunk fast path precedes this test;
# this does not establish whether a given neighboring chunk was available.
at(0x20bfa26,bytes.fromhex('44 38 7f 1c 74 12 48 8d 54 24 38 e8 0a de 2d 00'))
at(0x239d881,bytes.fromhex('0f b6 80 b9 00 00 00 90 3c 02 72 28'))
# Spider corridors draw one float per interior position before per-section
# supports/webs, then draw a bounded-three spawner position until placed.
at(0x2ab99fa,bytes.fromhex('80 7f 59 00 0f 84 cb 00 00 00'))
at(0x2ab9a0e,bytes.fromhex('f3 0f 10 35 fa 55 da 00'))
at(0x2ab9a40,bytes.fromhex('48 8b 4c 24 68 48 8b 01 ff 50 28 0f 2f c6 77 59'))
at(0x2ab9aa9,bytes.fromhex('ff c3 41 3b dd 7e 90 41 ff c6 41 83 fe 02'))
at(0x2ab9abd,bytes.fromhex('41 ff c7 41 83 ff 01 0f 8e 66 ff ff ff'))
at(0x2ab9c54,bytes.fromhex('80 7f 59 00 0f 84 61 01 00 00 80 7f 5a 00 0f 85 57 01 00 00'))
at(0x2ab9c68,bytes.fromhex('49 8b 06 ba 03 00 00 00 49 8b ce ff 50 08'))

# The structure-list builder appends type 3 (mineshaft) before conditionally
# appending type 15 (ancient city) to the same vector.
# Pin the intervening factory calls too: these additional generators may
# consume the population RNG, although their presence here does not establish
# that any of them intersects a particular city or consumes any draws there.
for call, target in ((0x28e2218,0x28ea650),(0x28e2225,0x28ea750),
        (0x28e2232,0x28ea800),(0x28e223f,0x28ea8c0),
        (0x28e224c,0x28ea970),(0x28e2259,0x28eaa20),
        (0x28e2266,0x28eaad0),(0x28e227c,0x28eab80),
        (0x28e228f,0x28eac40),(0x28e22ea,0x28ea4a0),
        (0x28e233b,0x28ead00)):
    raw=new.data[new.offset(call):new.offset(call)+5]
    assert raw[0]==0xe8 and call+5+struct.unpack_from('<i',raw,1)[0]==target
for call, target in ((0x28ea79f,0x2ace650),(0x28ea90f,0x2b220d0),
        (0x28ea9bf,0x2afbf10),(0x28eaa6f,0x2b0e6f0),
        (0x28eab1f,0x2abb510),(0x28eabde,0x2b0c070),
        (0x28eac9e,0x2b14380)):
    raw=new.data[new.offset(call):new.offset(call)+5]
    assert raw[0]==0xe8 and call+5+struct.unpack_from('<i',raw,1)[0]==target
for address, kind in ((0x28ea69d,5),(0x2ace662,6),(0x2b220e2,8),
        (0x2afbf22,10),(0x2b0e702,12),(0x2abb527,4),
        (0x2b0c090,11),(0x2b143a0,9),(0x28ea4f5,13)):
    at(address,bytes((0x41,0xb0,kind)))
# The first factory installs the vtable whose eligibility and start-construction
# methods match the independently decoded 1.18 stronghold methods. This ties
# native type 5 to strongholds without relying on a newer edition's enum.
at(0x28ea6aa,bytes.fromhex('48 8d 05 a7 2c 6a 01 49 89 06'))
for slot,target in ((0x28,0x2b16360),(0x30,0x2b164f0)):
    assert struct.unpack_from('<Q',new.data,new.offset(0x3f8d358+slot))[0]-new.base==target
# The cold linked-village eligibility initializer also has matching direct
# instructions. Its callees still need separate 1.19 validation.
at(0x2b163d2,bytes.fromhex('e8 a9 01 00 00'))
for previous,current in ((0x33de4b0,0x2b16360),(0x33de640,0x2b164f0),
                         (0x33de6d0,0x2b16580),(0x33df8d0,0x2b17780),
                         (0x33e9a00,0x2b218b0),(0x33e9c90,0x2b21b40),
                         (0x33de990,0x2b16840),(0x33dea60,0x2b16910),
                         (0x33df460,0x2b17310),(0x33df820,0x2b176d0),
                         (0x33dfe20,0x2b17cd0),(0x33e0210,0x2b180c0),
                         (0x33e1c00,0x2b19ab0),(0x33e1290,0x2b19140),
                         (0x33e8d80,0x2b20c30),(0x33e8ca0,0x2b20b50),
                         (0x33e2ab0,0x2b1a960),(0x33e29c0,0x2b1a870),
                         (0x2e23770,0x2525d10),(0x2e1a8b0,0x251ce50)):
    old_size,old_instructions=instructions(old,previous)
    new_size,new_instructions=instructions(new,current)
    assert old_size==new_size and len(old_instructions)==len(new_instructions)
    for (pa,ba,ia),(pb,bb,ib) in zip(old_instructions,new_instructions):
        assert pa==pb and len(ba)==len(bb)
        if ba!=bb:
            assert ((ia.startswith('call') and ib.startswith('call')) or
                    ('rip' in ia and 'rip' in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
# The common start wrapper and start-map machinery also match except for the
# dimension provider pointer moving from +0xc0 to +0xc8. This does not identify
# the concrete provider or prove that its returned seed equals a world seed.
for previous,current,shifted in ((0x2e1a720,0x251ccc0,0x7d),
                                 (0x2e1ab00,0x251d0a0,0x2b9)):
    old_size,old_instructions=instructions(old,previous)
    new_size,new_instructions=instructions(new,current)
    assert old_size==new_size and len(old_instructions)==len(new_instructions)
    seen=False
    for (pa,ba,ia),(pb,bb,ib) in zip(old_instructions,new_instructions):
        assert pa==pb and len(ba)==len(bb)
        if ba==bb:
            continue
        if pa==shifted:
            assert ba[:-4]==bb[:-4] and struct.unpack('<i',ba[-4:])[0]==0xc0 and struct.unpack('<i',bb[-4:])[0]==0xc8
            seen=True
        else:
            assert ((ia.startswith('call') and ib.startswith('call')) or
                    ('rip' in ia and 'rip' in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
    assert seen
# Static regional candidate logic uses the same scale, float selection
# threshold, and uint32-to-double scale as 1.18, not merely relocated code.
for before,after,length in ((0x4408984,0x385ea34,4),
                            (0x4408c20,0x385ecd0,8),
                            (0x4408d44,0x385edf4,4)):
    assert old.data[old.offset(before):old.offset(before)+length] == new.data[new.offset(after):new.offset(after)+length]
at(0x2b16420,bytes.fromhex('e9 1b 04 00 00'))
at(0x2b168df,bytes.fromhex('e8 2c 00 00 00'))
# The initialized-list path checks each cached chunk before the static path;
# static eligibility checks the wrapped squared radius and compares the
# resulting candidate chunk against the requested chunk.
at(0x2b163d7,bytes.fromhex('48 8b 8f 78 01 00 00 48 8b 87 70 01 00 00 48 3b c1'))
at(0x2b16854,bytes.fromhex('41 8b c0 41 0f af c0 41 8b c9 41 0f af c9 44 8b d2 03 c8 83 f9 64'))
at(0x2b168e4,bytes.fromhex('80 7c 24 20 00 74 12 48 8b 03 48 39 44 24 28'))
# The stronghold linked-village search constants match. The village factory
# can choose 34/8 or 27/10; the explicit-state model requires the first pair.
for before,after in ((0x44098cc,0x385f98c),(0x4409cb4,0x385fd78),
                     (0x4409cbc,0x385fd80),(0x4409560,0x385f620),
                     (0x4409040,0x385f0f4)):
    assert old.data[old.offset(before):old.offset(before)+4] == new.data[new.offset(after):new.offset(after)+4]
at(0x28e2151,bytes.fromhex('0f b6 c1 83 f0 01 44 8d 2c 45 08 00 00 00 b8 22 00 00 00 41 bf 1b 00 00 00 84 c9 44 0f 45 f8'))
at(0x28e21a0,bytes.fromhex('45 8b cd 45 8b c7 41 8b d4 48 8b cd e8 ff f6 23 00'))
at(0x2b218d2,bytes.fromhex('41 b0 07'))
at(0x2b218db,bytes.fromhex('48 8d 05 1e b9 46 01 48 89 07'))
assert struct.unpack_from('<Q',new.data,new.offset(0x3f8d200+0x28))[0]-new.base==0x2b21b40
# The randomized stone selector's three float thresholds are identical as
# data, not merely as relocated references. The prison and five-way piece
# methods also match apart from relocations and listed -8 virtual-slot shifts.
for before,after in ((0x4408d04,0x385edb4),(0x4408ee0,0x385ef90),
                     (0x4408f2c,0x385efd8)):
    assert old.data[old.offset(before):old.offset(before)+4] == new.data[new.offset(after):new.offset(after)+4]
# Prison-hall shell passes boundary flags to this selector before each write.
at(0x2b1f03c,bytes.fromhex('48 8d 1d 55 e3 46 01'))
assert struct.unpack_from('<Q',new.data,new.offset(0x3f8d398+8))[0]-new.base==0x2b17780
at(0x2b1f08f,bytes.fromhex('88 44 24 28 89 7c 24 20 44 8b cd 44 8b c6'))
at(0x2b1f0a5,bytes.fromhex('41 ff d2'))
at(0x2b1f0c4,bytes.fromhex('ff c7 83 ff 0a 7e 95 ff c6 83 fe 08 7e 80 ff c5 83 fd 04'))
for previous,current,shifted in (
    (0x33e7160,0x2b1f010,{0x53,0xfe,0x173,0x1e4,0x253,0x2c3}),
    (0x33e2c30,0x2b1aae0,{0x53,0x105,0x159,0x1b4,0x208,0x25e,
        0x2d3,0x343,0x3b3,0x423,0x493,0x4e9,0x574,0x623,0x679,
        0x704,0x78f,0x81a,0x900})):
    old_size,old_instructions=instructions(old,previous)
    new_size,new_instructions=instructions(new,current)
    assert old_size==new_size and len(old_instructions)==len(new_instructions)
    seen=set()
    for (pa,ba,ia),(pb,bb,ib) in zip(old_instructions,new_instructions):
        assert pa==pb and len(ba)==len(bb)
        if ba==bb:
            continue
        if pa in shifted:
            assert ba[:-1]==bb[:-1] and ba[-1]-bb[-1]==8 and ia.startswith('mov') and ib.startswith('mov')
            seen.add(pa)
        else:
            assert ((ia.startswith('call') and ib.startswith('call')) or
                    ('rip' in ia and 'rip' in ib)) and ba[:-4]==bb[:-4],(pa,ia,ib)
    assert seen==shifted
at(0x28e2232,bytes.fromhex("e8 c9 85 00 00"))
at(0x28e233b,bytes.fromhex("e8 c0 89 00 00"))
at(0x28ea849,bytes.fromhex("41 b0 03"))
at(0x28ea857,bytes.fromhex("48 8d 05 32 ac 67 01 48 89 06"))
at(0x28ea86b,bytes.fromhex("48 8b 57 08 48 3b 57 10 74 0a 48 89 32 48 83 47 08 08"))
at(0x28ead49,bytes.fromhex("41 b0 0f"))
at(0x28ead93,bytes.fromhex("48 8b 57 08 48 3b 57 10 74 0a 48 89 32 48 83 47 08 08"))
# The modern generator's factory moves this list through its constructors to
# generator +0x50, and population traverses that vector from begin to end.
at(0x28e1ec3,bytes.fromhex("48 8d 4d f0 e8 c4 01 00 00"))
at(0x28e1f80,bytes.fromhex("48 8b 4d f0 48 89 5d f0 48 89 4d c0 48 8d 45 c0 48 89 44 24 20"))
at(0x28e1fa1,bytes.fromhex("e8 3a a7 1a 00"))
at(0x2a8c730,bytes.fromhex("48 8b 8d c0 0a 00 00 48 89 4c 24 48 48 89 8d 20 0a 00 00 48 8b 01 45 33 e4 4c 89 21 48 89 44 24 38 4c 8d 4c 24 38 45 33 c0 48 8b cf e8 4f 56 ed ff"))
at(0x2961df7,bytes.fromhex("e8 04 78 87 ff"))
at(0x21d96cf,bytes.fromhex("48 8b 0f 48 c7 07 00 00 00 00 48 89 4b 50"))
at(0x2963df6,bytes.fromhex("49 8b 44 24 50 4c 8b 68 08 48 8b 18"))
at(0x2963e17,bytes.fromhex("4c 8b c6 48 8d 95 a0 01 00 00 48 8b 0b e8 f7 97 bb ff"))
at(0x2963e29,bytes.fromhex("48 83 c3 08 49 3b dd 75 de"))
# The per-feature dispatcher walks the start map's linked-list head in forward
# order, filtering on start bounds and invoking a callback. Start creation
# inserts into the same map through an FNV-hashed unordered-map helper. An
# empty bucket inserts before the list sentinel; a nonempty bucket uses its
# existing bucket links. Rehashing and prior insertions can change traversal,
# so no unconditional world-coordinate ordering is inferred here.
at(0x251d557,bytes.fromhex('48 8d 69 50'))
at(0x251d56e,bytes.fromhex('4c 8b 73 18 49 8b 1e 49 3b de'))
at(0x251d5be,bytes.fromhex('48 8b 03 48 8b d8 49 3b c6'))
at(0x251cdd4,bytes.fromhex('49 8d 4e 10 e8 43 c8 01 00'))
at(0x253963d,bytes.fromhex('45 0f b6 00 48 ba 25 23 22 84 e4 9c f2 cb'))
at(0x2539861,bytes.fromhex('48 8b 55 08 49 8d 40 01 48 89 47 10 48 89 2b 48 89 53 08 48 89 1a 48 89 5d 08'))
print("1.19 mineshaft eligibility and ancient-city population order audit passed")
