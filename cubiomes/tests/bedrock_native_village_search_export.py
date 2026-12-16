"""Independent native-climate/reference-search village oracle.

Uses NumPy MT/climate, Python search and independent tree construction with
original MSVC sort templates. No repository C model/client code is run.
Search/area geometry remains the documented approximate reference model.
"""
import argparse
import hashlib
import math
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import numpy as np
from bedrock_native_probe import NativePE
from bedrock_biome_parameters_probe import factory_entries
from bedrock_climate_tree_build_export import EXPECTED, Oracle, oracle_source, build, flatten
from bedrock_climate_tree_export import select
from bedrock_climate_export import climate
from bedrock_climate_point_export import point
from bedrock_offset_export import graph

ALLOWED={'plains','savanna','desert','taiga','snowy_tundra','snowy_taiga',
         'meadow','sunflower_plains'}
OCEANS={'ocean','deep_ocean','frozen_ocean','deep_frozen_ocean','cold_ocean',
        'deep_cold_ocean','lukewarm_ocean','deep_lukewarm_ocean','warm_ocean'}
DEEP={name for name in OCEANS if name.startswith('deep_')}


class World:
    def __init__(self,seed,entries,tree):
        self.seed=seed
        self.entries,self.tree=entries,tree
        self.nodes=[(box,list(range(start,start+count))) for box,start,count,_,_ in tree]
        self.states=list(climate(seed))
        self.offset=graph()
        self.biomes={}
        self.regions={}
        self.areas={}

    def biome(self,x,y,z):
        key=(x//4,y,z//4)
        if key not in self.biomes:
            params=point(self.states,self.offset,x,y,z)+[0]
            leaf=select(self.nodes,params,-1)
            self.biomes[key]=self.entries[self.tree[leaf][4]]['public_biome_symbol']
        return self.biomes[key]

    def candidate(self,rx,rz,kind='village'):
        key=(kind,rx,rz)
        if key not in self.regions:
            salt,spacing,span,triangle={
                'village':(10387312,34,26,True),
                'shipwreck':(165745295,24,20,False),
                'monument':(10387313,32,27,True)}[kind]
            seed=(self.seed+rx*341873128712+rz*132897987541+salt)&0xffffffff
            words=np.random.RandomState(seed).randint(0,2**32,4,dtype=np.uint32)
            if triangle:
                x=(int(words[0])%span+int(words[1])%span)//2
                z=(int(words[2])%span+int(words[3])%span)//2
            else:
                x,z=int(words[0])%span,int(words[1])%span
            self.regions[key]=(rx*spacing+x,rz*spacing+z)
        return self.regions[key]

    def area(self,x,y,z,radius,allowed):
        key=(x,y,z,radius,tuple(sorted(allowed)))
        if key in self.areas:
            return self.areas[key]
        x0,x1=(x-radius)//4,(x+radius)//4
        z0,z1=(z-radius)//4,(z+radius)//4
        by=((y-radius)//4)*4
        positions=[(x0,z0),(x1,z1),(x0,z1),(x1,z0)]
        positions.extend((qx,qz) for qx in range(x0,x1+1) for qz in range(z0,z1+1))
        accepted=all(self.biome(qx*4,by,qz*4) in allowed for qx,qz in positions)
        self.areas[key]=accepted
        return accepted

    def shipwreck(self,cx,cz):
        x,z=cx*16+8,cz*16+8
        biome=self.biome(x,63,z)
        shores={'beach','snowy_beach','mushroom_field_shore'}
        if biome not in OCEANS|shores:
            return False
        if not self.area(x,63,z,10 if biome in shores else 20,{biome}):
            return False
        for rz in range((cz-5)//32,(cz+4)//32+1):
            for rx in range((cx-5)//32,(cx+4)//32+1):
                mx,mz=self.candidate(rx,rz,'monument')
                if not (cx-5<=mx<=cx+4 and cz-5<=mz<=cz+4):
                    continue
                if (self.area(mx*16+8,63,mz*16+8,16,DEEP)
                    and self.area(mx*16+8,63,mz*16+8,29,OCEANS|{'river','frozen_river'})):
                    return False
        return True

    def accepted(self,cx,cz):
        x,z=cx*16+8,cz*16+8
        if self.biome(x,319,z) not in ALLOWED:
            return False
        # Inclusive quart footprint on the lowest plane of the retained
        # reference approximation, now using native block-Y climate depth.
        for qx in range((x-2)//4,(x+2)//4+1):
            for qz in range((z-2)//4,(z+2)//4+1):
                if self.biome(qx*4,316,qz*4) not in ALLOWED:
                    return False
        return True

    def linked(self):
        words=np.random.RandomState(self.seed&0xffffffff).randint(0,2**32,2,dtype=np.uint32)
        angle=float(np.float32(2*math.pi*float(np.float32(int(words[0])/2**32))))
        distance=40+int(words[1])%16
        result=[]
        for attempt in range(10000):
            x,z=math.floor(math.cos(angle)*distance),math.floor(math.sin(angle)*distance)
            placed=False
            for rx in range((x-8)//34,(x+7)//34+1):
                for rz in range((z-8)//34,(z+7)//34+1):
                    cx,cz=self.candidate(rx,rz)
                    if not (x-8<=cx<=x+7 and z-8<=cz<=z+7):
                        continue
                    if self.accepted(cx,cz):
                        result.append((cx*16,cz*16,attempt+1))
                        placed=True
                        break
                if placed:
                    break
            if len(result)==3:
                return result
            angle+=float(np.float32(.6 if placed else .25))*math.pi
            distance+=8 if placed else 4
        raise ValueError(f'Linked search exceeded budget for seed {self.seed}')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--algorithm',required=True,type=Path)
    parser.add_argument('--compiler',default='C:/msys64/mingw64/bin/g++.exe')
    parser.add_argument('--linked-seeds',nargs='*',type=lambda s:int(s,0),default=[22])
    parser.add_argument('--linked-seeds-from',type=Path)
    parser.add_argument('--output',required=True,type=Path)
    parser.add_argument('--shipwreck-output',type=Path)
    args=parser.parse_args()
    data=args.algorithm.read_bytes().replace(b'\r\n',b'\n')
    if hashlib.sha256(data).hexdigest()!=EXPECTED:
        raise ValueError('Unexpected MSVC source')
    entries=factory_entries(NativePE(args.exe))
    with tempfile.TemporaryDirectory(prefix='cubiomes-village-oracle-') as temp:
        cpp,exe=Path(temp)/'oracle.cpp',Path(temp)/'oracle.exe'
        cpp.write_text(oracle_source(data.decode()),encoding='ascii')
        subprocess.run([args.compiler,'-std=c++17','-O2',str(cpp),'-o',str(exe)],check=True)
        oracle=Oracle(exe)
        try:
            tree=flatten(build([{'box':e['ranges'],'source':i} for i,e in enumerate(entries)],oracle))
        finally:
            oracle.close()
    seeds=args.linked_seeds
    if args.linked_seeds_from:
        seeds=[int(s,0) for s in re.findall(r'UINT64_C\((0x[0-9a-fA-F]+|\d+)\)',
                                          args.linked_seeds_from.read_text())]
    viability=[0,1,262,0xffffffffffffffff,0x8000000000000000,
               0x7fffffffffffffff,4294967297,281474976710657]
    lines=['/* Independent NumPy climate/MT, Python tree and reference-geometry search. */',
           'static const struct { uint64_t seed,hash; int possible; } nativeVillageViabilityFixtures[] = {']
    worlds={}
    for seed in viability:
        world=World(seed,entries,tree)
        worlds[seed]=world
        digest=14695981039346656037
        count=0
        for rz in range(-4,5):
            for rx in range(-4,5):
                accepted=world.accepted(*world.candidate(rx,rz))
                count+=accepted
                digest=((digest^int(accepted))*1099511628211)&((1<<64)-1)
        lines.append(f'{{UINT64_C({seed}),UINT64_C({digest}),{count}}},')
        print(f'viability seed={seed}: possible={count}, hash={digest:016x}',file=sys.stderr,flush=True)
    lines.append('};\nstatic const struct { uint64_t seed; struct { int x,z; uint32_t attempts; } results[3]; } villageStrongholdFixtures[] = {')
    if args.shipwreck_output:
        ship_lines=['/* Independent native-climate shipwreck/monument-area oracle. */',
                    'static const struct { uint64_t seed,hash; int possible; } nativeShipwreckViabilityFixtures[] = {']
        for seed,world in worlds.items():
            digest=14695981039346656037
            count=0
            for rz in range(-4,5):
                for rx in range(-4,5):
                    accepted=world.shipwreck(*world.candidate(rx,rz,'shipwreck'))
                    count+=accepted
                    digest=((digest^int(accepted))*1099511628211)&((1<<64)-1)
            ship_lines.append(f'{{UINT64_C({seed}),UINT64_C({digest}),{count}}},')
            print(f'shipwreck seed={seed}: possible={count}, hash={digest:016x}',file=sys.stderr,flush=True)
        ship_lines.append('};\n')
        args.shipwreck_output.write_text('\n'.join(ship_lines),encoding='ascii')
    for seed in seeds:
        world=worlds.get(seed) or World(seed,entries,tree)
        rows=world.linked()
        lines.append('{UINT64_C('+str(seed)+'),{'+','.join('{'+','.join(map(str,r))+'}' for r in rows)+'}},')
        print(f'linked seed={seed}: {rows}',file=sys.stderr,flush=True)
    lines.append('};\n')
    args.output.write_text('\n'.join(lines),encoding='ascii')


if __name__=='__main__':
    main()
