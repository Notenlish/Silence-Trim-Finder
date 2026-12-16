"""Audit transcribed biome tables against static constructor MOV assignments.

Runs objdump only; no client code is executed. This is a deliberately narrow
annotation of the pinned, branch-free constructor's pointer assignments, not
an x86 execution engine. Unresolved table stores fail the audit.
"""
import argparse
import re
import subprocess
from bedrock_native_probe import NativePE
from bedrock_biome_parameters_probe import initial_entries, middle_tables, terrain_tables


def constructor_slots(disassembly, base):
    registers = {'rcx': 'object'}
    fields = {}
    for line in disassembly.splitlines():
        # GNU objdump separates instruction bytes and mnemonic with tabs.
        parts = line.split('\t')
        if len(parts)<3:
            continue
        instruction = parts[-1].strip()
        zero = re.fullmatch(r'xor\s+(r\d+)d,\1d', instruction)
        if zero:
            registers[zero[1]] = 0
            continue
        load = re.fullmatch(r'mov\s+(r[a-z0-9]+),QWORD PTR \[rip[^]]*\]\s*# 0x([0-9a-f]+)', instruction)
        if load:
            rva = int(load[2],16)-base
            registers[load[1]] = rva if 0x53d13e8<=rva<0x53d1638 else None
            continue
        copy = re.fullmatch(r'mov\s+(r[a-z0-9]+),(r[a-z0-9]+)', instruction)
        if copy:
            registers[copy[1]] = registers.get(copy[2])
            continue
        store = re.fullmatch(r'mov\s+QWORD PTR \[(rcx|r15)\+0x([0-9a-f]+)\],(r[a-z0-9]+)', instruction)
        if store and registers.get(store[1])=='object':
            offset = int(store[2],16)
            if offset>=0x20:
                fields[offset] = registers.get(store[3])
    return fields


def audit(pe, objdump):
    start,end = pe.function(0x346dfb0)
    result = subprocess.run([str(objdump), '-d', '-Mintel',
        f'--start-address={pe.base+start:#x}', f'--stop-address={pe.base+end:#x}',
        str(pe.path)], check=True, capture_output=True, text=True)
    fields = constructor_slots(result.stdout, pe.base)
    tables = list(zip([0x70,0x138,0x200,0x2c8,0x390],
                      (*middle_tables(), *terrain_tables())))
    checked = 0
    for offset,table in tables:
        for t,row in enumerate(table):
            for h,want in enumerate(row):
                at = offset+8*(5*t+h)
                if fields.get(at)!=want:
                    raise ValueError(f'Constructor +{at:#x}: transcription {want:#x}, '
                                     f'static assignment {fields.get(at)!r}')
                checked += 1
    initial = initial_entries(pe)
    for i in range(5):
        for offset,entry in [(0x20+8*i, initial[2+4*i]),
                             (0x48+8*i, initial[4+4*i])]:
            want = int(entry['biome_slot_rva'],16)
            if fields.get(offset)!=want:
                raise ValueError(f'Initial ocean table +{offset:#x} differs')
            checked += 1
    return checked


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    parser.add_argument('--objdump', required=True)
    args = parser.parse_args()
    print(f'{audit(NativePE(args.exe), args.objdump)} constructor table slots match static assignments')


if __name__=='__main__':
    main()
