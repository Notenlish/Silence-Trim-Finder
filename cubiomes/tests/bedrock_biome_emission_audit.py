"""Audit static C/E argument assignments in native peak/high emission blocks.

Only objdump is run. This annotates pointer/constant MOV/LEA assignments in
straight-line emission blocks; it does not run or emulate client code. Biome
selection branches and loop execution are outside this audit's scope.
"""
import argparse
import re
import struct
import subprocess
from bedrock_native_probe import NativePE
from bedrock_biome_parameters_probe import peak_entries, low_entries, valley_entries


def stack_offset(base, sign, value):
    return (0x100 if base=='rbp' else 0)+(int(value,16) if sign=='+' else -int(value,16))


def call_ranges(pe, assembly):
    registers, memory, calls = {}, {}, []

    def dereference(pointer):
        if not pointer:
            raise ValueError('Unresolved emission pointer')
        kind,address=pointer
        if kind=='data':
            return list(struct.unpack_from('<qq',pe.data,pe.offset(address)))
        if kind=='stack':
            values=[memory.get(address),memory.get(address+8)]
            if all(isinstance(v,int) for v in values):
                return values
        raise ValueError(f'Unresolved emission interval {pointer}')

    for line in assembly.splitlines():
        parts=line.split('\t')
        if len(parts)<3:
            continue
        op=parts[-1].strip()
        address=int(parts[0].strip().rstrip(':'),16)-pe.base
        load=re.fullmatch(r'mov\s+(r[a-z0-9]+),QWORD PTR \[rip[^]]*\]\s*# 0x([0-9a-f]+)',op)
        if load:
            rva=int(load[2],16)-pe.base
            try:
                registers[load[1]]=struct.unpack_from('<q',pe.data,pe.offset(rva))[0]
            except ValueError:
                registers[load[1]]=None
            continue
        data=re.fullmatch(r'lea\s+(r[a-z0-9]+),\[rip[^]]*\]\s*# 0x([0-9a-f]+)',op)
        if data:
            registers[data[1]]=('data',int(data[2],16)-pe.base)
            continue
        stack=re.fullmatch(r'lea\s+(r[a-z0-9]+),\[(rsp|rbp)([+-])0x([0-9a-f]+)\]',op)
        if stack:
            registers[stack[1]]=('stack',stack_offset(*stack.groups()[1:]))
            continue
        store=re.fullmatch(r'mov\s+QWORD PTR \[(rsp|rbp)([+-])0x([0-9a-f]+)\],(r[a-z0-9]+)',op)
        if store:
            memory[stack_offset(*store.groups()[:3])]=registers.get(store[4])
            continue
        reload=re.fullmatch(r'mov\s+(r[a-z0-9]+),QWORD PTR \[(rsp|rbp)([+-])0x([0-9a-f]+)\]',op)
        if reload:
            registers[reload[1]]=memory.get(stack_offset(*reload.groups()[1:]))
            continue
        copy=re.fullmatch(r'mov\s+(r[a-z0-9]+),(r[a-z0-9]+)',op)
        if copy:
            registers[copy[1]]=registers.get(copy[2])
            continue
        # Middle helper's negative erosion-4 path prepares its continent
        # pointer in RAX before jumping to the common argument store/call.
        # Record that predecessor separately; linear scanning later reaches
        # the positive predecessor, which has a different continent interval.
        if address==0x346ee4e and op=='jmp    0x14346ee84':
            calls.append((address,dereference(registers.get('rax')),
                          dereference(memory.get(0x28))))
        if op=='call   0x143470540':
            calls.append((address,dereference(memory.get(0x20)),dereference(memory.get(0x28))))
            for register in ['rax','rcx','rdx','r8','r9','r10','r11']:
                registers[register]=None
    return calls


def audit(pe,objdump):
    checked=0
    for function,rvas,high,count in [
        (0x346f620,[0x440d290,0x440a960],False,11),
        (0x346f030,[0x440d280,0x440d2a0,0x440a950,0x440a980],True,13)]:
        start,end=pe.function(function)
        result=subprocess.run([str(objdump),'-d','-Mintel',
            f'--start-address={pe.base+start:#x}',f'--stop-address={pe.base+end:#x}',
            str(pe.path)],check=True,capture_output=True,text=True)
        calls=call_ranges(pe,result.stdout)
        if len(calls)!=count:
            raise ValueError(f'Unexpected surface call count in {function:#x}')
        for rva in rvas:
            entries=peak_entries(pe,rva,high_slice=high)
            # Each of the 25 cells emits the same C/E argument sequence.
            for cell in range(25):
                for i,(call,continent,erosion) in enumerate(calls):
                    entry=entries[2*(cell*count+i)]
                    if entry['ranges'][2:4]!=[continent,erosion]:
                        raise ValueError(f'C/E emission differs: call {call:#x}, '
                                         f'pass {rva:#x}, cell {cell}')
                    checked+=1
    start,end=pe.function(0x346fb60)
    result=subprocess.run([str(objdump),'-d','-Mintel',
        f'--start-address={pe.base+start:#x}',f'--stop-address={pe.base+end:#x}',
        str(pe.path)],check=True,capture_output=True,text=True)
    calls=call_ranges(pe,result.stdout)
    if len(calls)!=13:
        raise ValueError('Unexpected low-slice surface call count')
    # Two fixed calls, then ten calls per cell plus the explicit t==0 tail.
    schedule=calls[:2]
    for t in range(5):
        for _ in range(5):
            schedule+=calls[2:13 if t==0 else 12]
    for rva in [0x440d2d0,0x440a930]:
        entries=low_entries(pe,rva)
        if len(entries)!=2*len(schedule):
            raise ValueError('Unexpected low-slice emission schedule')
        for i,(call,continent,erosion) in enumerate(schedule):
            if entries[2*i]['ranges'][2:4]!=[continent,erosion]:
                raise ValueError(f'Low C/E emission differs: call {call:#x}, pair {i}')
            checked+=1
    start,end=pe.function(0x3470110)
    result=subprocess.run([str(objdump),'-d','-Mintel',
        f'--start-address={pe.base+start:#x}',f'--stop-address={pe.base+end:#x}',
        str(pe.path)],check=True,capture_output=True,text=True)
    calls=call_ranges(pe,result.stdout)
    if len(calls)!=11:
        raise ValueError('Unexpected valley surface call count')
    schedule=calls[:10]+calls[10:]*25
    entries=valley_entries(pe)
    if len(entries)!=2*len(schedule):
        raise ValueError('Unexpected valley emission schedule')
    for i,(call,continent,erosion) in enumerate(schedule):
        if entries[2*i]['ranges'][2:4]!=[continent,erosion]:
            raise ValueError(f'Valley C/E emission differs: call {call:#x}, pair {i}')
        checked+=1
    start,end=pe.function(0x346e8f0)
    result=subprocess.run([str(objdump),'-d','-Mintel',
        f'--start-address={pe.base+start:#x}',f'--stop-address={pe.base+end:#x}',
        str(pe.path)],check=True,capture_output=True,text=True)
    calls=call_ranges(pe,result.stdout)
    by_address={row[0]:row for row in calls}
    if len(calls)!=18:
        raise ValueError('Unexpected middle call/predecessor count')
    for rva,positive in [(0x440d270,False),(0x440d2b0,False),
                         (0x440a940,True),(0x440a9a0,True)]:
        schedule=calls[:2]
        for t in range(5):
            for _ in range(5):
                schedule+=calls[2:10]
                if not positive:
                    schedule += [by_address[0x346ee0f],by_address[0x346ee4e]]
                else:
                    schedule += [by_address[0x346ee8d]]
                schedule += [by_address[a] for a in
                             (0x346eec3,0x346eef9,0x346ef42,0x346ef84)]
                if t==0:
                    schedule += [by_address[0x346efd0]]
        entries=peak_entries(pe,rva,middle_slice=True)
        if len(entries)!=2*len(schedule):
            raise ValueError('Unexpected middle emission schedule')
        for i,(call,continent,erosion) in enumerate(schedule):
            if entries[2*i]['ranges'][2:4]!=[continent,erosion]:
                raise ValueError(f'Middle C/E emission differs: call {call:#x}, pair {i}')
            checked+=1
    return checked


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--objdump',required=True)
    args=parser.parse_args()
    print(f'{audit(NativePE(args.exe),args.objdump)} surface-slice C/E emissions match static call arguments')


if __name__=='__main__':
    main()
