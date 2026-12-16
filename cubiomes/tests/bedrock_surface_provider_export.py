"""Independent Python/NumPy provider fixtures, sharing audited C tree data.

Climate sampling and tree traversal are independent Python implementations;
the saved tree and native-entry transcription are shared, so this does not
independently establish game parity.
"""
import argparse
import re
from pathlib import Path
from bedrock_climate_export import climate
from bedrock_climate_point_export import point
from bedrock_climate_tree_export import select
from bedrock_offset_export import graph
from bedrock_biome_corner_export import choose

ROOT=Path(__file__).resolve().parent.parent
def tree_data():
    text=(ROOT/'tables/bedrock_climate_tree_1_18_30.h').read_text()
    nodepart,biomepart=text.split('static const int16_t defaultClimateTreeBiomes[] = {')
    lookup=[]
    for line in nodepart.splitlines():
        if not line.startswith('{{{'): continue
        nums=list(map(int,re.findall(r'INT64_C\((-?\d+)\)',line)))
        match=re.search(r'\}\},(\d+),(\d+),(\d+)\},',line)
        if len(nums)!=14 or not match: raise ValueError('Unexpected tree node')
        start,count,_=map(int,match.groups())
        lookup.append((list(zip(nums[::2],nums[1::2])),list(range(start,start+count))))
    biomes=biomepart.split('};')[0].strip().split(',')
    if len(lookup)!=len(biomes): raise ValueError('Tree biome count differs')
    return lookup,biomes
def render():
    lookup,biomes=tree_data();offset=graph();rows=[];volumes=[]
    cases=[(1,42,-16,-64,32),(42,1,64,0,-48),(1,42,-512,64,-512),(1,1,-10000,64,-10000),
           (1,1,-19488,64,-4128)]
    for seed,provider,ox,oy,oz in cases:
        states=list(climate(seed));levels=4;cells={}
        for x in range(4):
            for z in range(4):
                cached=-1
                for y in range(levels):
                    cx=ox//8-1+x;cy=oy//8-1+y;cz=oz//8-1+z
                    p=point(states,offset,cx*8,cy*8,cz*8)+[0]
                    cached=select(lookup,p,cached)
                    cells[(cx,cy,cz)]=biomes[cached]
        result=[]
        for z in range(16):
            for x in range(16):
                i=z*16+x;local=i%20-2
                if local<0 or local>=16: local=15
                xyz=(ox+x,oy+local,oz+z);corner=choose(provider,*xyz)
                cell=(xyz[0]//8+((corner>>2)&1),xyz[1]//8+((corner>>1)&1),xyz[2]//8+(corner&1))
                result.append(cells[cell])
        rows.append((seed,provider,ox,oy,oz,result))
        if len(rows) in (1,3):
            volume=[]
            for y in range(16):
                for z in range(16):
                    for x in range(16):
                        xyz=(ox+x,oy+y,oz+z);corner=choose(provider,*xyz)
                        cell=(xyz[0]//8+((corner>>2)&1),xyz[1]//8+((corner>>1)&1),xyz[2]//8+(corner&1))
                        volume.append(cells[cell])
            volumes.append(volume)
    lines=['/* Python/NumPy provider fixtures; native tree data is shared. */']
    for i,volume in enumerate(volumes):
        lines.append('static const int surfaceProviderVolumeExpected%d[]={%s};'%(i,','.join(volume)))
    for i,(_,_,_,_,_,values) in enumerate(rows):
        lines.append('static const int surfaceProviderExpected%d[]={%s};'%(i,','.join(values)))
    lines.append('static const struct { uint64_t seed; uint32_t provider; int x,y,z; const int *biomes; } surfaceProviderFixtures[]={')
    for i,(seed,provider,x,y,z,_) in enumerate(rows):
        lines.append('{UINT64_C(%d),%du,%d,%d,%d,surfaceProviderExpected%d},'%(seed,provider,x,y,z,i))
    return '\n'.join(lines+['};',''])
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--check',action='store_true');a=p.parse_args()
    path=ROOT/'tests/bedrock_surface_provider_fixtures.h';data=render()
    if a.check:
        if path.read_text(encoding='ascii')!=data: raise ValueError('Provider fixtures differ')
    else:path.write_text(data,encoding='ascii')
