"""Read-only pinned-client audit of surface stream wiring and an unused argument.

This checks decoded instruction anchors, not a general interprocedural proof
that every provider, feature callback or custom generator consumes zero draws.
"""
import argparse
import json
import re
import struct
import subprocess
from collections import deque
from bedrock_native_probe import NativePE
from bedrock_mesa_surface_audit import imported_symbol


def disassemble(pe,objdump,start,end):
    return subprocess.check_output([objdump,'-d','-M','intel',
        f'--start-address={pe.base+start:#x}',f'--stop-address={pe.base+end:#x}',str(pe.path)],text=True)


def audit_direct_callees(pe,objdump):
    queue=deque((f,0) for f in (0x3354b10,0x324f6c0,0x3355d90))
    seen=set();missing=set();indirect=0
    targets={0xc3f1e0,0xc3f280,0x324c1c0,0xef79f0,0xef7aa0}
    while queue:
        function,depth=queue.popleft()
        try: start,end=pe.function(function)
        except ValueError:
            missing.add(function);continue
        if start in seen:continue
        seen.add(start)
        if end-start>30000: raise ValueError(f'Oversized callee {start:#x}')
        body=disassemble(pe,objdump,start,end)
        indirect+=len(re.findall(r'\bcall\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',body))
        for match in re.finditer(r'\b(?:call|jmp)\s+0x([0-9a-f]+)',body):
            target=int(match[1],16)-pe.base
            if target in targets: raise ValueError(f'Direct workspace/MT path {start:#x} -> {target:#x}')
            if depth<2:queue.append((target,depth+1))
    expected={0x33afeb0,0x3ab3ce8,0x3ab41a0,0x3ab47ec,0x3ab47f4,
              0x3ab4810,0x3ab4818,0x3ab4fdc,0x3ab4fe2,0x3ab4fe8}
    if missing!=expected: raise ValueError(f'Unexpected non-unwind targets: {missing ^ expected}')
    for address,slot,name in ((0x3ab47ec,0x408deb0,'AcquireSRWLockExclusive'),
        (0x3ab47f4,0x408dea0,'AcquireSRWLockShared'),(0x3ab4810,0x408dea8,'ReleaseSRWLockExclusive'),
        (0x3ab4818,0x408deb8,'ReleaseSRWLockShared'),(0x3ab4fdc,0x408d930,'memcpy'),
        (0x3ab4fe2,0x408d938,'memmove'),(0x3ab4fe8,0x408d940,'memset')):
        at=pe.offset(address);prefix=pe.data[at:at+3]
        size=7 if prefix==b'\x48\xff\x25' else 6
        if prefix!=b'\x48\xff\x25' and prefix[:2]!=b'\xff\x25': raise ValueError('Unexpected import thunk')
        disp=struct.unpack_from('<i',pe.data,at+size-4)[0]
        if address+size+disp!=slot or imported_symbol(pe,slot)!=name: raise ValueError('Unexpected import target')
    leaf=disassemble(pe,objdump,0x33afeb0,0x33aff61)
    if re.search(r'\bcall\b',leaf) or len(re.findall(r'\bret\b',leaf))!=2:
        raise ValueError('Unexpected leaf noise helper')
    for start,end in ((0x2a3f630,0x2a3f68a),(0x2a40200,0x2a402bf)):
        leaf=disassemble(pe,objdump,start,end)
        if re.search(r'\bcall\b',leaf) or len(re.findall(r'\bret\b',leaf))!=1:
            raise ValueError(f'Unexpected collection leaf {start:#x}')
    if pe.data[pe.offset(0x3ab41a5):pe.offset(0x3ab41a5)+8]!=bytes.fromhex('b902000000cd29c3'):
        raise ValueError('Unexpected fast-fail stub')
    if pe.data[pe.offset(0x3ab3ce8):pe.offset(0x3ab3ce8)+5]!=bytes.fromhex('e963220cfd'):
        raise ValueError('Unexpected allocator thunk')
    return {'unwind_bodies':len(seen),'non_unwind_targets':len(missing),
            'classified':'7 import thunks, leaf noise, fast-fail, allocator thunk',
            'indirect_calls':indirect,'depth':2}


def allocator_writer_candidates(pe):
    _,base,_,raw,size=next(section for section in pe.sections if section[0]=='.text')
    code=pe.data[raw:raw+size];functions={}
    pattern=rb'(?=([\x48-\x4f][\x89\x8d][\x05\x0d\x15\x1d\x25\x2d\x35\x3d])(.{4}))'
    for match in re.finditer(pattern,code,re.S):
        address=base+match.start();target=address+7+struct.unpack('<i',match[2])[0]
        if target not in (0x54679f0,0x4b5ace8): continue
        try: start,_=pe.function(address)
        except ValueError: continue
        entry=functions.setdefault(start,[0,0])
        if target==0x54679f0 and match[1][1]==0x89:entry[0]+=1
        if target==0x4b5ace8 and match[1][1]==0x8d:entry[1]+=1
    writers=[value for value in functions.values() if value[0]]
    return {'writer_functions':len(writers),'without_default_vtable_reference':sum(not value[1] for value in writers)}


def modern_context_store_candidates(pe):
    _,base,_,raw,size=next(section for section in pe.sections if section[0]=='.text')
    code=pe.data[raw:raw+size]
    pattern=rb'(?=([\x48-\x4f]\x89[\x80-\xbf])\x40\x0c\x00\x00)'
    result=[]
    for match in re.finditer(pattern,code):
        address=base+match.start()
        try:start,_=pe.function(address)
        except ValueError:continue
        if 0x3350000<=start<0x3360000:result.append(address)
    if result!=[0x335423e]:raise ValueError(f'Unexpected direct store candidates: {result}')
    return {'range':'modern function starts 0x3350000..0x3360000',
            'candidate_qword_stores':[hex(x) for x in result]}


def audit_terrain_record_callees(pe,objdump):
    queue=deque([(0x3245d40,0)]);seen=set();missing=set();indirect=0
    targets={0xc3f1e0,0xc3f280,0x324c1c0,0xef79f0,0xef7aa0}
    while queue:
        function,depth=queue.popleft()
        try:start,end=pe.function(function)
        except ValueError:missing.add(function);continue
        if start in seen:continue
        seen.add(start);body=disassemble(pe,objdump,start,end)
        indirect+=len(re.findall(r'\bcall\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',body))
        for match in re.finditer(r'\b(?:call|jmp)\s+0x([0-9a-f]+)',body):
            target=int(match[1],16)-pe.base
            if target in targets:raise ValueError(f'Unexpected record callback RNG path {start:#x} -> {target:#x}')
            if depth<2:queue.append((target,depth+1))
    if missing!={0x2a3f630,0x2a40200}:raise ValueError('Unexpected record callback leaf targets')
    for slot,name in ((0x408e3e8,'_invalid_parameter_noinfo_noreturn'),
                      (0x408d3b0,'?_Xlength_error@std@@YAXPEBD@Z')):
        if imported_symbol(pe,slot)!=name:raise ValueError('Unexpected error handler import')
    return {'unwind_bodies':len(seen),'call_free_record_leaves':len(missing),
            'indirect_calls':indirect,'depth':2}


def audit_density_callees(pe,objdump):
    queue=deque([(0x3355770,0)]);seen=set();missing=set();indirect=[]
    targets={0xc3f1e0,0xc3f280,0x324c1c0,0xef79f0,0xef7aa0}
    while queue:
        function,depth=queue.popleft()
        try:start,end=pe.function(function)
        except ValueError:missing.add(function);continue
        if start in seen:continue
        seen.add(start);body=disassemble(pe,objdump,start,end)
        for line in body.splitlines():
            if re.search(r'\bcall\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',line):
                match=re.match(r'\s*([0-9a-f]+):',line)
                if match:indirect.append(int(match[1],16)-pe.base)
            match=re.search(r'\b(?:call|jmp)\s+0x([0-9a-f]+)',line)
            if match:
                target=int(match[1],16)-pe.base
                if target in targets:raise ValueError(f'Unexpected density RNG path {start:#x} -> {target:#x}')
                if depth<2:queue.append((target,depth+1))
    if missing!={0x3ab41a0,0x3ab4fdc,0x3ab4fe8} or indirect!=[0x33594aa]:
        raise ValueError('Unexpected density callee or indirect call set')
    if imported_symbol(pe,0x408e3e8)!='_invalid_parameter_noinfo_noreturn':
        raise ValueError('Unexpected density error handler')
    return {'unwind_bodies':len(seen),'non_unwind_targets':len(missing),
            'indirect_calls':len(indirect),'depth':2}


def audit_climate_sampling(pe,objdump):
    expected={0x33ad790:[0x3053db0]*4,0x3053db0:[0x3052d80],
              0x3052d80:[0x3052e80],0x3052e80:[]}
    for function,calls in expected.items():
        start,end=pe.function(function)
        if start!=function:raise ValueError('Unexpected climate function range')
        body=disassemble(pe,objdump,start,end)
        found=[int(m,16)-pe.base for m in re.findall(r'\bcall\s+0x([0-9a-f]+)',body)]
        if found!=calls or re.search(r'\b(?:call|jmp)\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',body):
            raise ValueError(f'Unexpected climate calls at {function:#x}')
        for target in re.findall(r'\bj[a-z]+\s+0x([0-9a-f]+)',body):
            destination=int(target,16)-pe.base
            if not start<=destination<end:raise ValueError(f'External climate jump {function:#x} -> {destination:#x}')
    return {'bodies':len(expected),'indirect_calls':0,'external_jumps':0}


def audit_biome_classification(pe,objdump):
    expected={0x3212f70:[0x3211da0,0x3211da0,0x3212ee0,0x3211da0,0x3212ee0,0x3ab3a40],
              0x3211da0:[],0x3212ee0:[0x3211da0,0x3212ee0],0x3ab3a40:[]}
    for function,calls in expected.items():
        start,end=pe.function(function)
        if start!=function:raise ValueError('Unexpected biome classification function range')
        body=disassemble(pe,objdump,start,end)
        found=[int(m,16)-pe.base for m in re.findall(r'\bcall\s+0x([0-9a-f]+)',body)]
        if found!=calls or re.search(r'\b(?:call|jmp)\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',body):
            raise ValueError(f'Unexpected biome classification calls at {function:#x}')
        outside=[]
        for target in re.findall(r'\bj[a-z]+\s+0x([0-9a-f]+)',body):
            destination=int(target,16)-pe.base
            if not start<=destination<end:outside.append(destination)
        if outside!=([0x3ab41a0] if function==0x3ab3a40 else []):
            raise ValueError(f'Unexpected biome classification jump at {function:#x}')
    return {'bodies':len(expected),'indirect_calls':0,'external_jumps':'stack-check fast-fail only'}


def audit_biome_jitter(pe,objdump):
    start,end=pe.function(0x2edd9c0)
    if start!=0x2edd9c0:raise ValueError('Unexpected jitter function range')
    body=disassemble(pe,objdump,start,end)
    if re.search(r'\b(?:call|jmp)\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',body) or re.search(r'\bcall\b',body):
        raise ValueError('Unexpected jitter call or indirect jump')
    for target in re.findall(r'\bj[a-z]+\s+0x([0-9a-f]+)',body):
        destination=int(target,16)-pe.base
        if not start<=destination<end:raise ValueError('Unexpected jitter external branch')
    return {'bodies':1,'calls':0,'external_jumps':0}


def audit_biome_storage_cleanup(pe,objdump):
    layouts=((0x2b51900,0x51822e0,0x2b47840),(0x2b51420,0x5182118,0x2b47800),
             (0x2b50f30,0x51821b0,0x2b477c0),(0x2b50a20,0x5181fe8,0x2b47780),
             (0x2b504c0,0x5182080,0x2b47740),(0x2b4ff90,0x5181eb8,0x2b47700),
             (0x2b4fa70,0x5181f50,0x2b476c0),(0x2b4f540,0x5182708,0x2b47680),
             (0x2b4f010,0x51827a0,0x2b47630))
    start,end=pe.function(0x2b39300);body=disassemble(pe,objdump,start,end)
    calls=[int(x,16)-pe.base for x in re.findall(r'\bcall\s+0x([0-9a-f]+)',body)]
    constructors=[f for f in calls if f in {entry[0] for entry in layouts}]
    if constructors!=[entry[0] for entry in layouts]+[layouts[0][0]]:
        raise ValueError('Unexpected biome storage constructor selection')
    for constructor,vtable,destructor in layouts:
        a,b=pe.function(constructor);code=disassemble(pe,objdump,a,b)
        if not re.search(rf'lea\s+rax,.*# 0x{pe.base+vtable:x}',code):
            raise ValueError(f'Unexpected biome storage vtable setup {constructor:#x}')
        if struct.unpack_from('<Q',pe.data,pe.offset(vtable))[0]!=pe.base+destructor:
            raise ValueError(f'Unexpected biome storage destructor {vtable:#x}')
        a,b=pe.function(destructor);code=disassemble(pe,objdump,a,b)
        calls=[int(x,16)-pe.base for x in re.findall(r'\bcall\s+0x([0-9a-f]+)',code)]
        if calls!=[0x3ab3ce8] or re.search(r'\b(?:call|jmp)\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',code):
            raise ValueError(f'Unexpected biome storage destructor calls {destructor:#x}')
    return {'constructors':len(layouts),'destructors':'allocator thunk only'}


def audit(pe,objdump):
    for rva,value in ((0x4408d8c,.3),(0x440904c,.8),(0x4408d04,.2),
                      (0x4409838,4),(0x440890c,.0016666668234393),(0x4408c88,.15)):
        at=pe.offset(rva)
        if pe.data[at:at+4]!=struct.pack('<f',value):
            raise ValueError(f'Unexpected temperature constant {rva:#x}')
    checks=[
        (0x2b0add4,r'xor\s+ebx,ebx'),
        (0x2b0ae9a,r'mov\s+QWORD PTR \[rsi\+0x148\],rbx'),
        (0x2b0aea1,r'mov\s+QWORD PTR \[rsi\+0x150\],rbx'),
        (0x2b0aea8,r'mov\s+QWORD PTR \[rsi\+0x158\],rbx'),
        (0x2b0b256,r'lea\s+rcx,\[rsi\+0x148\]'),
        (0x2b0b25d,r'call\s+0x140fe48e0'),
        (0xfe4959,r'call\s+0x140ff0e00'),
        (0xff0e9c,r'xor\s+edx,edx'),
        (0xff0ea1,r'call\s+0x143ab4fe8'),
        (0x2b0b35a,r'cmp\s+BYTE PTR \[rsi\+0xe0a\],0x0'),
        (0x2b0b361,r'je\s+0x142b0b3b6'),
        (0x2b0b3a2,r'call\s+0x142b198c0'),
        (0x2b0b3af,r'call\s+0x142b198c0'),
        (0x2b19995,r'call\s+0x142b46be0'),
        (0x2b46bf5,r'lea\s+rax,.*# 0x1451822e0'),
        (0x2b46bfc,r'mov\s+QWORD PTR \[rcx\],rax'),
        (0x32453c0,r'mov\s+rsi,rdx'),
        (0x32453c3,r'mov\s+r12,rcx'),
        (0x32453c6,r'lea\s+r14,\[rdx\+0x78\]'),
        (0x32453ce,r'call\s+0x14324c1c0'),
        (0x32453d3,r'mov\s+r13,rax'),
        (0x32453d6,r'mov\s+QWORD PTR \[rsp\+0x50\],rax'),
        (0x32453e4,r'add\s+rax,0xa1810'),
        (0x32453ea,r'mov\s+QWORD PTR \[rsp\+0x70\],rax'),
        (0x324c1d5,r'mov\s+rsi,rcx'),
        (0x324c1d8,r'mov\s+ecx,DWORD PTR \[rcx\+0xa0\]'),
        (0x324c1de,r'call\s+QWORD PTR .*# 0x14408dba8'),
        (0x324c1e4,r'test\s+rax,rax'),
        (0x324c1e7,r'jne\s+0x14324c2c5'),
        (0x324c1fc,r'mov\s+edx,0xa225f'),
        (0x324c217,r'lea\s+rdi,\[rax\+0x27\]'),
        (0x324c21b,r'and\s+rdi,0xffffffffffffffe0'),
        (0x324c223,r'lea\s+rbp,\[rdi\+0x10\]'),
        (0x324c250,r'call\s+QWORD PTR \[rax\+0x10\]'),
        (0x324c253,r'mov\s+ecx,DWORD PTR \[rsi\+0xa0\]'),
        (0x324c259,r'mov\s+rdx,rdi'),
        (0x324c25c,r'call\s+QWORD PTR .*# 0x14408dba0'),
        (0x324c29e,r'mov\s+rax,rbp'),
        (0x324c2c5,r'add\s+rax,0x10'),
        (0xb75f59,r'call\s+0x140b76300'),
        (0xb75f5e,r'mov\s+r8,QWORD PTR \[rax\]'),
        (0xb75f67,r'call\s+QWORD PTR \[r8\+0x10\]'),
        (0xb76320,r'lea\s+rax,.*# 0x1454679f0'),
        (0xb76341,r'lea\s+rax,.*# 0x144b5ace8'),
        (0xb7634f,r'mov\s+QWORD PTR .*# 0x1454679f0'),
        (0xb7e02a,r'lea\s+rsi,.*# 0x144b5ace8'),
        (0xb7e063,r'cmp\s+DWORD PTR .*# 0x1454679e8'),
        (0xb7e069,r'jg\s+0x140b7e257'),
        (0xb7e263,r'cmp\s+DWORD PTR .*0xffffffff\s+# 0x1454679e8'),
        (0xb7e270,r'mov\s+QWORD PTR .*# 0x1454679f0'),
        (0xb7626f,r'rex\.W jmp\s+QWORD PTR .*# 0x14408e1c0'),
        (0xb76283,r'rex\.W jmp\s+QWORD PTR .*# 0x14408e1b0'),
        (0xb7b960,r'call\s+0x140b76300'),
        (0xb7b96b,r'mov\s+r8,QWORD PTR \[rcx\+0x8\]'),
        (0xb7b972,r'call\s+r8'),
        (0xb7b994,r'call\s+QWORD PTR .*# 0x14408e3e8'),
        (0x32464f8,r'lea\s+rcx,\[r12\+0x78\]'),
        (0x32464fd,r'call\s+0x14324c1c0'),
        (0x3246502,r'mov\s+r15,rax'),
        (0x3246505,r'add\s+r15,0xa1810'),
        (0x324653a,r'lea\s+rcx,\[r15\+0x20\]'),
        (0x3246540,r'call\s+0x140c3f1e0'),
        (0x3246961,r'mov\s+rcx,QWORD PTR \[r12\+0x10\]'),
        (0x3246969,r'call\s+QWORD PTR \[rax\+0x368\]'),
        (0x324696f,r'mov\s+edx,eax'),
        (0x3246971,r'lea\s+rcx,\[r15\+0x20\]'),
        (0x3246975,r'call\s+0x140c3f1e0'),
        (0x32469ce,r'xor\s+edx,eax'),
        (0x32469d4,r'call\s+0x140c3f1e0'),
        (0x32454d4,r'imul\s+edx,DWORD PTR \[r14\+0x4\],0x7ebe2d5'),
        (0x32454dc,r'imul\s+eax,DWORD PTR \[r14\],0x14609048'),
        (0x32454e3,r'add\s+edx,eax'),
        (0x32454e5,r'lea\s+rcx,\[r13\+0xa1830\]'),
        (0x32454ec,r'call\s+0x140c3f1e0'),
        (0x3245503,r'lea\s+rdi,\[r13\+0x1800\]'),
        (0x324550a,r'lea\s+rax,\[rdi\+0xa0000\]'),
        (0x3245511,r'mov\s+QWORD PTR \[rbp-0x78\],rdi'),
        (0x3245515,r'mov\s+QWORD PTR \[rbp-0x70\],rax'),
        (0x3245594,r'mov\s+rax,QWORD PTR \[r12\]'),
        (0x3245598,r'mov\s+rdi,QWORD PTR \[rax\+0x170\]'),
        (0x324f7b3,r'mov\s+rcx,QWORD PTR \[r14\+0x50\]'),
        (0x324f7ba,r'call\s+QWORD PTR \[rax\+0x368\]'),
        (0x324f7c0,r'mov\s+eax,eax'),
        (0x2b781b6,r'mov\s+rbx,QWORD PTR \[rcx\+0x250\]'),
        (0x2b781d0,r'lea\s+rcx,\[rbx\+0x590\]'),
        (0x2b781de,r'call\s+0x140d6e2a0'),
        (0x2b781f3,r'lea\s+rcx,\[rbx\+0x550\]'),
        (0x2b78201,r'call\s+0x140d6e2a0'),
        (0x2b78215,r'cmp\s+BYTE PTR \[rax\+0x20\],0x7'),
        (0x2b7821b,r'mov\s+rax,QWORD PTR \[rax\]'),
        (0xc089dd,r'call\s+0x143ab4fee'),
        (0x32455d0,r'lea\s+rdx,\[rbp\+0x70\]'),
        (0x32455d7,r'call\s+rdi'),
        (0x324569e,r'mov\s+rax,QWORD PTR \[rbp\+0x70\]'),
        (0x32456a2,r'mov\s+QWORD PTR \[rsp\+0x20\],rax'),
        (0x32456b1,r'lea\s+rdx,\[rbp\+0x78\]'),
        (0x3245733,r'mov\s+rdx,QWORD PTR \[rsp\+0x50\]'),
        (0x324573b,r'call\s+0x143244f90'),
        (0x3355ddf,r'mov\s+rax,QWORD PTR \[rbp\+0x2280\]'),
        (0x3355de6,r'mov\s+QWORD PTR \[rbp-0x10\],rax'),
        (0x3355dea,r'mov\s+rax,QWORD PTR \[rbp\+0x2288\]'),
        (0x3355df1,r'mov\s+QWORD PTR \[rbp-0x20\],rax'),
        (0x335678a,r'mov\s+rax,QWORD PTR \[rbp-0x20\]'),
        (0x335678e,r'mov\s+rcx,QWORD PTR \[rax\+0x38\]'),
        (0x33567af,r'call\s+QWORD PTR \[rax\+0x10\]'),
        (0x3263420,r'mov\s+r9d,DWORD PTR \[r9\]'),
        (0x3263423,r'add\s+rcx,0x8'),
        (0x3263427,r'jmp\s+0x143245d40'),
        (0x3245d46,r'mov\s+rax,QWORD PTR \[rcx\]'),
        (0x3245d5a,r'mov\s+r10,QWORD PTR \[rax\+0x108\]'),
        (0x3245dce,r'call\s+0x142a3d310'),
        (0x3245ddf,r'jmp\s+0x142a3d490'),
        (0x3356730,r'mov\s+rax,QWORD PTR \[rbp-0x10\]'),
        (0x3356734,r'mov\s+QWORD PTR \[rsp\+0x30\],rax'),
        (0x335675c,r'call\s+0x143353fc0'),
        (0x3356b10,r'mov\s+rax,QWORD PTR \[rcx\+0xc20\]'),
        (0x3359676,r'lea\s+rax,.*# 0x145241188'),
        (0x32451a4,r'call\s+0x140c3f280'),
        (0x324518e,r'lea\s+rcx,\[rdi\+0xa1830\]'),
        (0x3245290,r'mov\s+rcx,QWORD PTR \[rsp\+0x50\]'),
        (0x3245298,r'add\s+rcx,0xa1810'),
        (0x324529f,r'mov\s+QWORD PTR \[rbp-0x80\],rcx'),
        (0xef79f4,r'add\s+rcx,0x20'),
        (0xef79f8,r'call\s+0x140c3f280'),
        (0xef7ab2,r'add\s+rcx,0x20'),
        (0xef7ab6,r'call\s+0x140c3f280'),
        (0x309c8eb,r'lea\s+edi,\[r11-0x1\]'),
        (0x309c919,r'mov\s+rcx,QWORD PTR \[rcx\+0x8\]'),
        (0x309c91d,r'cmp\s+rdx,rcx'),
        (0x309c928,r'shl\s+eax,0x4'),
        (0x309c92b,r'add\s+eax,r12d'),
        (0x309c93d,r'movzx\s+eax,WORD PTR \[rdx\+rax\*2\]'),
        (0x309c941,r'sub\s+ax,WORD PTR \[r10\+0x8\]'),
        (0x309c946,r'movsx\s+ecx,ax'),
        (0x309c949,r'cmp\s+ecx,edi'),
        (0x309c94b,r'cmovl\s+edi,ecx'),
        (0x3245272,r'mov\s+rcx,QWORD PTR \[r14\+0xcb0\]'),
        (0x324527e,r'movzx\s+ecx,WORD PTR \[r14\+0x64\]'),
        (0x324528b,r'mov\s+WORD PTR \[rsp\+0x70\],cx'),
        (0x32452b1,r'lea\s+rax,\[rsp\+0x68\]'),
        (0x32452bf,r'mov\s+QWORD PTR \[rbp-0x50\],rax'),
        (0x2b0ad94,r'mov\s+DWORD PTR \[rsi\+0x64\],edx'),
        (0x2b0aed7,r'mov\s+QWORD PTR \[rsi\+0xcb0\],rbx'),
        (0x3245646,r'mov\s+edx,0x100'),
        (0x324564e,r'call\s+0x142d7ce90'),
        (0x324568b,r'mov\s+QWORD PTR \[rsp\+0x38\],rbx'),
        (0x324566c,r'lea\s+rax,.*# 0x14522cbb0'),
        (0x3245673,r'mov\s+QWORD PTR \[rbp-0x20\],rax'),
        (0x3245677,r'mov\s+QWORD PTR \[rbp-0x18\],rsi'),
        (0x324567f,r'mov\s+QWORD PTR \[rbp\+0x18\],rax'),
        (0x3245699,r'mov\s+QWORD PTR \[rsp\+0x28\],rax'),
        (0x32456b8,r'call\s+rdi'),
        (0x32456ec,r'call\s+0x142b0dc70'),
        (0x2b0dc76,r'add\s+rcx,0xcb0'),
        (0x2b0dc97,r'mov\s+QWORD PTR \[rcx\],rax'),
        (0x3355df5,r'mov\s+rcx,QWORD PTR \[rbp\+0x2298\]'),
        (0x3355e1f,r'mov\s+WORD PTR \[rsp\+0x78\],ax'),
        (0x3355e30,r'call\s+0x143095f10'),
        (0x33594aa,r'call\s+QWORD PTR .*# 0x14408e3e8'),
        (0x3355e35,r'call\s+0x140b76300'),
        (0x3355e3d,r'mov\s+r8,QWORD PTR \[rcx\+0x8\]'),
        (0x3355e49,r'call\s+r8'),
        (0x3355e86,r'call\s+0x140b76300'),
        (0x3355e8e,r'mov\s+r8,QWORD PTR \[rcx\+0x8\]'),
        (0x3355e9a,r'call\s+r8'),
        (0x3354b2d,r'call\s+0x140b76300'),
        (0x3354b3d,r'call\s+QWORD PTR \[rax\+0x8\]'),
        (0x3355c06,r'call\s+0x1433549b0'),
        (0x335421d,r'xor\s+eax,eax'),
        (0x3354237,r'mov\s+QWORD PTR \[rdi\+0xc38\],rax'),
        (0x335423e,r'mov\s+QWORD PTR \[rdi\+0xc40\],rax'),
        (0x33543fd,r'call\s+0x143356b20'),
        (0x335453e,r'mov\s+rax,rdi'),
        (0x31c96fd,r'call\s+0x143354170'),
        (0x31c9702,r'jmp\s+0x1431c970b'),
        (0x31c970b,r'jmp\s+0x1431c9783'),
        (0x31c9783,r'mov\s+QWORD PTR \[rsi\],rax'),
        (0x3357682,r'mov\s+rsi,QWORD PTR \[r12\+0xc40\]'),
        (0x3357694,r'test\s+rsi,rsi'),
        (0x3357697,r'je\s+0x143357789'),
        (0x335768a,r'lea\s+r14,\[r12\+0x870\]'),
        (0x33577b3,r'mov\s+QWORD PTR \[rbp\+0x430\],r14'),
        (0x33577ff,r'lea\s+r8,\[rbp\+0x430\]'),
        (0x335780e,r'call\s+0x143359080'),
        (0x335908e,r'mov\s+rbp,r8'),
        (0x33590e9,r'mov\s+r8,rbp'),
        (0x33590f4,r'call\s+0x143359630'),
        (0x3359650,r'mov\s+rax,QWORD PTR \[r8\]'),
        (0x3359671,r'call\s+0x14324b570'),
        (0x324b5a8,r'mov\s+rax,QWORD PTR \[rdx\]'),
        (0x324b5ab,r'mov\s+QWORD PTR \[rcx\+0x8\],rax'),
        (0x324f91a,r'mov\s+rcx,QWORD PTR \[r13\+0x8\]'),
        (0x324f91e,r'call\s+0x1433ad790'),
        (0x324fc28,r'call\s+0x142edd9c0'),
        (0x324fc9f,r'call\s+0x142b14f90'),
        (0x2b14fdb,r'lea\s+rbx,\[rcx\+0x260\]'),
        (0x2b14fea,r'call\s+QWORD PTR .*# 0x14408d528'),
        (0x2b15040,r'call\s+0x142b2c390'),
        (0x2b1506a,r'call\s+QWORD PTR \[rax\]'),
        (0x2b15082,r'mov\s+rax,QWORD PTR \[r15\+0x148\]'),
        (0x2b150c2,r'call\s+QWORD PTR \[rax\]'),
        (0x2b150ce,r'call\s+0x142b2a740'),
        (0x2b150e6,r'call\s+QWORD PTR \[rax\]'),
        (0x2b150f8,r'call\s+QWORD PTR .*# 0x14408d538'),
        (0x33549dc,r'mov\s+rcx,QWORD PTR \[rcx\+0xc40\]'),
        (0x33547e0,r'mov\s+rcx,QWORD PTR \[rcx\+0xc40\]'),
        (0x33547e7,r'test\s+rcx,rcx'),
        (0x33547ea,r'je\s+0x143354844'),
        (0x3354812,r'call\s+0x143508f10'),
        (0x3354ef6,r'call\s+0x1433547b0'),
        (0x3355384,r'call\s+0x1433547b0'),
        (0x33549e3,r'test\s+rcx,rcx'),
        (0x33549e6,r'je\s+0x143354ae4'),
        (0x3354a12,r'call\s+0x143508f10'),
        (0x3354ae4,r'movaps\s+xmm0,xmm6'),
        (0x3508f6f,r'call\s+0x142ab96b0'),
        (0x3508f79,r'cmp\s+rax,QWORD PTR \[rdi\+0x8\]'),
        (0x3508f7d,r'je\s+0x143508fbe'),
        (0x3508fd1,r'call\s+0x143509090'),
        (0x3356706,r'mov\s+DWORD PTR \[rbp\+0x10ac\],eax'),
        (0x335676f,r'mov\s+QWORD PTR \[rax\+rcx\*8\],r13'),
        (0x33567c9,r'cmp\s+r13,QWORD PTR .*# 0x1453cfdc8'),
        (0x33567d0,r'je\s+0x1433567fe'),
        (0x33567d2,r'movzx\s+ecx,WORD PTR \[rbp\+0x10ac\]'),
        (0x33567d9,r'inc\s+cx'),
        (0x33567f1,r'cmp\s+WORD PTR \[rdx\],cx'),
        (0x33567f4,r'cmovge\s+rax,rdx'),
        (0x33567fb,r'mov\s+WORD PTR \[rdx\],ax'),
        (0x32450c8,r'movsx\s+ecx,WORD PTR \[rax\+0xc8\]'),
        (0x32450dc,r'mov\s+DWORD PTR \[rsp\+0x4c\],ecx'),
        (0x324522b,r'call\s+QWORD PTR \[r10\+0x8\]'),
        (0x324522f,r'cmp\s+BYTE PTR \[rbp-0x36\],0x0'),
        (0x3245235,r'movzx\s+edi,WORD PTR \[rbp-0x38\]'),
        (0x3245239,r'sub\s+di,0x8'),
        (0x3245243,r'movzx\s+edi,WORD PTR \[rax\+0xc8\]'),
        (0x32452a7,r'movsx\s+eax,di'),
        (0x32452aa,r'sub\s+eax,DWORD PTR \[rsp\+0x4c\]'),
        (0x32452ae,r'mov\s+DWORD PTR \[rbp-0x54\],eax'),
        (0x309c95f,r'cmp\s+edi,DWORD PTR \[rsp\+0x140\]'),
        (0x309c966,r'jle\s+0x14309cd8e'),
        (0x2fa1ba7,r'lea\s+edi,\[r8\+0x1\]'),
        (0x2fa1be6,r'cmp\s+DWORD PTR \[rax\],0x0'),
        (0x2fa1c63,r'addss\s+xmm6,xmm0'),
        (0x2fa1c6e,r'jae\s+0x142fa1ca5'),
        (0x2fa1c9b,r'jae\s+0x142fa1ca5'),
        (0x2fa1ca8,r'movsx\s+edi,di'),
        (0x2fa1cad,r'jle\s+0x142fa1d02'),
        (0x2fa1cd8,r'xorps\s+xmm1,xmm1'),
        (0x2fa1cee,r'addss\s+xmm2,xmm0'),
        (0x2fa1cf2,r'subss\s+xmm2,xmm1'),
        (0x2fa1cfe,r'subss\s+xmm7,xmm2'),
        (0x309c1be,r'call\s+0x142fa1b90'),
        (0x309c1ca,r'setb\s+bl'),
        (0x2fa0c29,r'mov\s+edx,0x4d2'),
        (0x2fa0c32,r'call\s+0x143050290'),
        (0x2fa0c3f,r'mov\s+edx,0xd80'),
        (0x2fa0c44,r'mov\s+r8d,0x3'),
        (0x2fa0c63,r'mov\s+edx,0x929'),
        (0x2fa0c68,r'mov\s+r8d,0x1'),
        (0x305032e,r'call\s+0x140c3f1e0'),
        (0x3050334,r'xor\s+r8d,r8d'),
        (0x3050414,r'call\s+0x142c55210'),
        (0x2c55289,r'call\s+QWORD PTR \[rax\+0x28\]'),
        (0x2c552a3,r'call\s+QWORD PTR \[rax\+0x28\]'),
        (0x2c552b5,r'call\s+QWORD PTR \[rax\+0x28\]'),
        (0x2c55309,r'call\s+QWORD PTR \[rax\+0x8\]'),
        (0x2c5532b,r'mov\s+DWORD PTR \[rdi\+0x3fc\],ecx'),
    ]
    for address,pattern in checks:
        assembly=disassemble(pe,objdump,address,address+12)
        instruction=next((line.split('\t')[-1].strip() for line in assembly.splitlines()
                          if re.match(rf'\s*{pe.base+address:x}:',line)),'')
        if not re.fullmatch(pattern,instruction):
            raise ValueError(f'{address:#x}: unexpected instruction {instruction!r}')
    imports=subprocess.check_output([objdump,'-p',str(pe.path)],text=True)
    for slot,name in (('0408dba8','FlsGetValue'),('0408dba0','FlsSetValue')):
        if not re.search(rf'^\s*{slot}\s+\S+\s+\S+\s+{name}\s*$',imports,re.M):
            raise ValueError(f'Unexpected workspace import {slot}: {name}')
    for slot,target in ((0x4b5acf0,0xb76260),(0x4b5acf8,0xb76280)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Unexpected allocator vtable slot {slot:#x}')
    for slot,name in ((0x408e1c0,'malloc'),(0x408e1b0,'free')):
        if imported_symbol(pe,slot)!=name: raise ValueError(f'Unexpected allocator import {slot:#x}')
    for slot,name in ((0x408d588,'_Query_perf_frequency'),(0x408d580,'_Query_perf_counter'),
                      (0x408d3a8,'?_Xbad_function_call@std@@YAXXZ'),
                      (0x408e3e8,'_invalid_parameter_noinfo_noreturn'),(0x408d528,'_Mtx_lock'),
                      (0x408d530,'?_Throw_C_error@std@@YAXH@Z'),(0x408d538,'_Mtx_unlock')):
        if imported_symbol(pe,slot)!=name: raise ValueError(f'Unexpected terrain import {slot:#x}')
    start,end=pe.function(0x3353fc0)
    assembly=disassemble(pe,objdump,start,end)
    # Function pushes8/sub50 => caller arg6 at entry+30 is current rsp+88.
    # No stack pointer adjustment or frame rebasing occurs inside its body.
    if re.search(r'\[rsp\+0x88\]',assembly):
        raise ValueError('Previously unused final-selection argument is referenced')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x5241190))[0]!=pe.base+0x324f6c0:
        raise ValueError('Unexpected concrete biome-provider callback')
    for slot in (0x5184aa8,0x50fab00,0x5056ed8):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+0x2b781b0:
            raise ValueError(f'Unexpected Level seed getter at {slot:#x}')
    if imported_symbol(pe,0x408d948)!='memcmp':raise ValueError('Unexpected seed key comparison import')
    thunk=pe.offset(0x3ab4fee)
    if pe.data[thunk:thunk+2]!=b'\xff\x25' or 0x3ab4ff4+struct.unpack_from('<i',pe.data,thunk+2)[0]!=0x408d948:
        raise ValueError('Unexpected seed key comparison thunk')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x5241378))[0]!=pe.base+0x3354b10:
        raise ValueError('Unexpected modern aquifer factory callback')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x522cbc0))[0]!=pe.base+0x3263420:
        raise ValueError('Unexpected terrain-write callback slot')
    for base in (0x522d2f8,0x5241208,0x5241e10):
        for slot,target in ((0x40,0x3245df0),(0x50,0x3245390)):
            if struct.unpack_from('<Q',pe.data,pe.offset(base+slot))[0]!=pe.base+target:
                raise ValueError(f'Unexpected generator stage slot {base:#x}+{slot:#x}')
    for slot,target in ((0x52413a0,0x3355d90),(0x5241fa8,0x3359ec0)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Unexpected terrain writer slot {slot:#x}')
    for function in (0x324f6c0,0x3355770,0x3355d90,0x3354b10,
                     0x33ad790,0x3212f70,0xd64e90,0x2edd9c0,0x2b14f90,
                     0x3245d40,0x2a3d310,0x2a3d490,0x2a364a0,0x1a1c130,
                     0xb8a220,0xb7b8d0,0xb7b940,0x2b781b0,0xd6e2a0,0xc08990):
        start,end=pe.function(function)
        body=disassemble(pe,objdump,start,end)
        if re.search(r'call\s+(?:0x140c3f(?:1e0|280)|0x14324c1c0)\b',body):
            raise ValueError(f'Unexpected direct MT seed/raw or workspace call in {function:#x}')
        if function in (0x2b781b0,0xd6e2a0,0xc08990) and re.search(r'\bcall\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',body):
            raise ValueError(f'Unexpected indirect call in seed getter path {function:#x}')
        expected_calls={0x2b781b0:[0xd6e2a0,0xd6e2a0],
                        0xd6e2a0:[0xc08990,0xc08990],0xc08990:[0x3ab4fee]}
        if function in expected_calls:
            calls=[int(m,16)-pe.base for m in re.findall(r'\bcall\s+0x([0-9a-f]+)',body)]
            if calls!=expected_calls[function]:raise ValueError(f'Unexpected seed getter calls {function:#x}')
    expected_indirect={
        0x3354b10:[0x3354b3d],
        0x324f6c0:[0x324f7ba,0x324fcf0,0x324fd41],
        0x3355d90:[0x3355e49,0x3355e9a,0x3355ef1,0x3355efa,0x3355ff6,0x3355fff,
                   0x33562c6,0x33562cf,0x33567af,0x335689c,0x33568af,0x33568b8,0x3356988]}
    for function,expected in expected_indirect.items():
        start,end=pe.function(function);body=disassemble(pe,objdump,start,end)
        found=[]
        for line in body.splitlines():
            if re.search(r'\bcall\s+(?:QWORD PTR|r(?:ax|bx|cx|dx|si|di|8|9|10|11|12|13|14|15))\b',line):
                match=re.match(r'\s*([0-9a-f]+):',line)
                if match:found.append(int(match[1],16)-pe.base)
        if found!=expected:raise ValueError(f'Unexpected indirect call list for {function:#x}')
    graph=audit_direct_callees(pe,objdump)
    return {'instruction_checks':len(checks),'seed_coefficients':[341872712,132899541],
            'workspace_terrain_buffer':'base+0x1800 through base+0xa1800 exclusive',
            'workspace_mt_seed_address':'base+0xa1830',
            'surface_driver_receives':'workspace base as second argument',
            'workspace_acquisition':'fiber-local lookup or allocation and fiber-local registration',
            'other_workspace_caller':'separate population/structure vtable stage, execution order not proven here',
            'final_selection_forwarded_argument':'unused; traced to aquifer factory, not established as RNG',
            'biome_provider_callback':'0x324f6c0',
            'direct_mt_or_workspace_calls_in_twenty_audited_bodies':False,
            'provider_level_seed_getter':'three inspected vtables use 0x2b781b0',
            'terrain_record_leaves':'call-free record copy and heap insertion',
            'terrain_write_callback':'chunk-owned record insertion via 0x3263420 -> 0x3245d40',
            'bounded_direct_callee_scan':graph,
            'terrain_record_callee_scan':audit_terrain_record_callees(pe,objdump),
            'density_callee_scan':audit_density_callees(pe,objdump),
            'climate_sampling_call_graph':audit_climate_sampling(pe,objdump),
            'biome_classification_call_graph':audit_biome_classification(pe,objdump),
            'biome_jitter_call_graph':audit_biome_jitter(pe,objdump),
            'biome_storage_cleanup':audit_biome_storage_cleanup(pe,objdump),
            'allocator_writer_candidates':allocator_writer_candidates(pe),
            'modern_context_store_candidates':modern_context_store_candidates(pe),
            'full_pre_surface_consumption_proven':False}


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--objdump',default='objdump')
    args=parser.parse_args()
    print(json.dumps(audit(NativePE(args.exe),args.objdump),indent=2))
