"""Compare a 1.19 world's raw saved biome records with the city models.

Usage: python this_script.py <world-db-directory> <world-seed> <compare-exe>

Read-only: scans SST files without the LevelDB manifest or WAL. Records can be
stale or absent, and a live world can change during scanning. Highest internal
sequence is selected only among scanned records; tombstones are honored when
seen. This is diagnostic evidence, not a consistent snapshot or parity proof.
Requires the build's bedrock_ancient_city_biome_compare executable.
"""
import argparse
import collections
import json
import struct
import subprocess
import sys
from pathlib import Path

from bedrock_ancient_city_biome_record_probe import sample_biome
from bedrock_ancient_city_overlap_probe import table_entries


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("db",type=Path)
    parser.add_argument("seed",type=int)
    parser.add_argument("compare_exe",type=Path)
    args=parser.parse_args()
    if not args.db.is_dir() or not args.compare_exe.is_file():
        parser.error("db directory and compare executable must exist")
    if not -(1<<63)<=args.seed<(1<<64):
        parser.error("seed must fit a signed or unsigned 64-bit value")
    records={}
    files=0
    for path in sorted(args.db.iterdir()):
        if path.suffix not in (".ldb",".sst"):
            continue
        files+=1
        try:
            for key,value in table_entries(path.read_bytes()):
                if len(key)!=17 or key[8]!=0x2b:
                    continue
                chunk=struct.unpack_from("<ii",key)
                trailer=struct.unpack_from("<Q",key,9)[0]
                sequence,kind=trailer>>8,trailer&255
                if kind not in (0,1):
                    raise ValueError(f"unknown internal record type {kind}")
                current=records.get(chunk)
                if current is None or sequence>current[0]:
                    records[chunk]=(sequence,kind,value)
                elif sequence==current[0] and (kind,value)!=(current[1],current[2]):
                    raise ValueError(f"conflicting records at {chunk}, sequence {sequence}")
        except (OSError,ValueError,struct.error) as error:
            raise SystemExit(f"cannot scan {path}: {error}") from error
    if not files:
        raise SystemExit("no SST files found")
    samples=[]
    for (cx,cz),(_,kind,value) in sorted(records.items()):
        if not kind:
            continue
        x,z=cx*16,cz*16
        if not (-30000000<=x<=30000000 and -30000000<=z<=30000000):
            continue
        try:
            biome=sample_biome(value,x,-27,z)
        except (ValueError,IndexError,struct.error) as error:
            raise SystemExit(f"invalid biome record at {cx},{cz}: {error}") from error
        samples.append((x,z,biome))
    if not samples:
        raise SystemExit("no biome samples found")
    text="".join(f"{x} {z} {biome}\n" for x,z,biome in samples)
    completed=subprocess.run([str(args.compare_exe.resolve()),str(args.seed&((1<<64)-1))],
                             input=text,text=True,capture_output=True,check=True)
    rows=[tuple(map(int,line.split())) for line in completed.stdout.splitlines()]
    if len(rows)!=len(samples):
        raise SystemExit("comparison helper returned an unexpected record count")
    summaries={}
    for name,statusIndex,valueIndex in (("certificate",3,4),("estimate",5,6)):
        counts=collections.Counter()
        mismatches=[]
        for sample,row in zip(samples,rows):
            if len(row)!=7 or tuple(row[:3])!=sample:
                raise SystemExit("comparison helper returned mismatched input")
            status,value=row[statusIndex],row[valueIndex]
            if status==2:
                counts["inconclusive"]+=1
            elif status!=0 or value not in (0,1):
                counts["errors"]+=1
            elif bool(value)==(sample[2]==190):
                counts["matches"]+=1
            else:
                counts["mismatches"]+=1
                if len(mismatches)<20:
                    mismatches.append({"x":sample[0],"z":sample[1],"savedBiome":sample[2],"predictedDeepDark":value})
        summaries[name]={"matches":counts["matches"],"mismatches":counts["mismatches"],
                         "inconclusive":counts["inconclusive"],"errors":counts["errors"],
                         "firstMismatches":mismatches}
    print(json.dumps({"seed":args.seed,"sstFiles":files,"samples":len(samples),
                      "warning":"Raw SST scan; manifest and WAL are not read.",**summaries},indent=2))


if __name__=="__main__":
    main()
