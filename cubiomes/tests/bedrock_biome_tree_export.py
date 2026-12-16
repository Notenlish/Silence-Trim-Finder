"""Independent tree/order/lookup oracle on the transcribed default entries.

Uses Python construction/traversal and original, hash-verified MSVC sorting
templates. No repository C generator or client code is executed. Input entry
transcription is shared: these vectors do NOT independently prove emissions.
"""
import argparse
import hashlib
from pathlib import Path
import random
import subprocess
import tempfile
from bedrock_native_probe import NativePE
from bedrock_biome_parameters_probe import factory_entries
from bedrock_climate_tree_build_export import EXPECTED, Oracle, oracle_source, build, flatten, tree_hash, node
from bedrock_climate_tree_export import select


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    parser.add_argument('--algorithm', required=True, type=Path)
    parser.add_argument('--compiler', default='C:/msys64/mingw64/bin/g++.exe')
    parser.add_argument('--tree-output', type=Path)
    parser.add_argument('--volume-output', type=Path)
    parser.add_argument('--village-output', type=Path)
    args=parser.parse_args()
    data=args.algorithm.read_bytes().replace(b'\r\n',b'\n')
    if hashlib.sha256(data).hexdigest()!=EXPECTED:
        raise ValueError('Unrecognized versioned MSVC source')
    entries=factory_entries(NativePE(args.exe))
    items=[{'box':entry['ranges'],'source':i} for i,entry in enumerate(entries)]
    with tempfile.TemporaryDirectory(prefix='cubiomes-biome-tree-') as temp:
        cpp,exe=Path(temp)/'oracle.cpp',Path(temp)/'oracle.exe'
        cpp.write_text(oracle_source(data.decode()),encoding='ascii')
        subprocess.run([args.compiler,'-std=c++17','-O2',str(cpp),'-o',str(exe)],check=True)
        oracle=Oracle(exe)
        try:
            tree=flatten(build(items,oracle))
        finally:
            oracle.close()
    lookup=[(box,list(range(start,start+count))) for box,start,count,_,_ in tree]
    if args.tree_output:
        lines=['/* Generated native-model tree; entry-emission parity remains unverified. */',
               'static const BedrockClimateTreeNode defaultClimateTree[] = {']
        lines.extend(node(box,start,count,leaf)+',' for box,start,count,leaf,_ in tree)
        lines.append('};\nstatic const int16_t defaultClimateTreeBiomes[] = {')
        lines.append(','.join(entries[source]['public_biome_symbol'] if leaf else '-1'
                              for _,_,_,leaf,source in tree))
        lines.append('};\n')
        args.tree_output.write_text('\n'.join(lines),encoding='ascii')
    sources={row[4]:i for i,row in enumerate(tree) if row[3]}
    queries=[]
    # A zero-distance cached point for every named biome exercises tie retention.
    names=set()
    for source,entry in enumerate(entries):
        name=entry['public_biome_symbol']
        if name in names:
            continue
        names.add(name)
        point=[(lo+hi)//2 for lo,hi in entry['ranges']]
        queries.extend([(point,-1),(point,sources[source])])
    rng=random.Random(1830)
    previous=-1
    for i in range(256):
        if i%2:
            box=entries[rng.randrange(len(entries))]['ranges']
            point=[rng.choice([lo-1,lo,hi,hi+1]) for lo,hi in box]
        else:
            point=[rng.randrange(-15000,15001) for _ in range(6)]+[0]
        queries.extend([(point,-1),(point,previous)])
        previous=select(lookup,point,-1)
    print('/* Independent MSVC sort + Python tree/traversal; shared entry transcription. */')
    print(f'static const size_t fullTreeNodeCount={len(tree)};')
    print(f'static const uint64_t fullTreeHash=UINT64_C({tree_hash(tree)});')
    print('static const FullTreeFixture fullTreeFixtures[] = {')
    for point,cache in queries:
        leaf=select(lookup,point,cache)
        if leaf<0:
            raise ValueError('No selected leaf')
        source=tree[leaf][4]
        cached='UINT32_MAX' if cache<0 else str(cache)
        print('{{'+','.join(map(str,point))+'},'+f'{cached},{leaf},{source},'
              +entries[source]['public_biome_symbol']+'},')
    print('};')
    from bedrock_climate_export import climate
    from bedrock_climate_point_export import point as climate_point
    from bedrock_offset_export import graph
    offset=graph()
    positions=[(0,0,0),(1,1,1),(-1,2,-1),(-4,3,-4),(-5,54,7),
               (8,-64,-9),(12345,319,-34567),(-100,32767,200),
               (-100,32768,200),(-100,65536,200),(-100,-32769,200),
               (29999999,63,-29999999),(30000000,-1,30000000),
               (-30000000,-2147483648,30000000)]
    print('static const SeededBiomeFixture seededBiomeFixtures[] = {')
    states_by_seed={}
    for seed in [0,1,42,4294967297,0xffffffffffffffff,0x8000000000000000]:
        states=list(climate(seed))
        states_by_seed[seed]=states
        for xyz in positions:
            params=climate_point(states,offset,*xyz)+[0]
            leaf=select(lookup,params,-1)
            biome=entries[tree[leaf][4]]['public_biome_symbol']
            print('{UINT64_C('+str(seed)+'),{'+','.join(map(str,xyz))+'},'+biome+'},')
    print('};')
    if args.volume_output:
        ranges=[(1,-3,-5,3,3,63,2),(4,-2,-3,3,3,-16,2),
                (16,-2,1,2,2,16,2),(64,3,-2,2,2,16,2),
                (256,-2,3,2,2,0,2),(1,29999999,-30000000,2,2,63,2)]
        lines=['/* Independent Python climate/tree volumes; shared audited entries. */']
        cases=[]
        for seed,states in states_by_seed.items():
            for r in ranges:
                scale,x,z,sx,sz,y,sy=r
                values=[]
                for dy in range(sy):
                    for dz in range(sz):
                        for dx in range(sx):
                            bx,bz,by=x+dx,z+dz,y+dy
                            if scale!=1:
                                center=(scale//8)*4 if scale>4 else 0
                                bx,bz,by=bx*scale+center,bz*scale+center,by*4
                            params=climate_point(states,offset,bx,by,bz)+[0]
                            leaf=select(lookup,params,-1)
                            values.append(entries[tree[leaf][4]]['public_biome_symbol'])
                name=f'nativeVolume{len(cases)}'
                lines.append('static const int '+name+'[] = {'+','.join(values)+'};')
                cases.append('{UINT64_C('+str(seed)+'),{'+','.join(map(str,r))+'},'+name+'},')
        lines.append('static const struct { uint64_t seed; Range range; const int *expected; } biomeFixtures[] = {')
        lines.extend(cases)
        lines.append('};\n')
        args.volume_output.write_text('\n'.join(lines),encoding='ascii')
    if args.village_output:
        cases=[(-100,-100,13,-64,320),(-100,-100,13,-64,14),
               (-100,-100,13,12,320),(-100,-100,13,20,320),
               (30,35,9,-64,320),(30,35,9,11,320),(30,35,9,-64,10),
               (30,35,9,-64,0),(30,34,1,-64,320),(30,34,1,-64,0),
               (30,34,32767,-64,320),(30,34,32766,-64,320),
               (30,34,-32768,-64,320),(30,34,-32767,-64,320)]
        allowed={'plains','savanna','desert','taiga','snowy_tundra',
                 'snowy_taiga','meadow','sunflower_plains'}
        lines=['/* Independent seed-1 native climate/tree village footprint cases. */',
               'static const int nativeVillageCases[][6] = {']
        for cx,cz,y,min_y,max_y in cases:
            low=max(((y-2+32768)%65536)-32768,min_y)
            high=min(((y+2+32768)%65536)-32768,max_y)
            accepted=1
            for bx in range(cx*16+6,cx*16+11,4):
                for bz in range(cz*16+6,cz*16+11,4):
                    for by in range(low,high+1,4):
                        params=climate_point(states_by_seed[1],offset,bx,by,bz)+[0]
                        leaf=select(lookup,params,-1)
                        if entries[tree[leaf][4]]['public_biome_symbol'] not in allowed:
                            accepted=0
            lines.append('{'+','.join(map(str,(cx,cz,y,min_y,max_y,accepted)))+'},')
        lines.append('};\n')
        args.village_output.write_text('\n'.join(lines),encoding='ascii')


if __name__=='__main__':
    main()
