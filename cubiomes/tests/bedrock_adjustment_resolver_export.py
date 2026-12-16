"""Generate rule-resolution fixtures from inventory and independent sample bits.

Only positions whose scaled coordinates exactly match saved NumPy samples are
used; no runtime C rule table or resolver output participates in the oracle.
"""
import argparse
import json
import re
import struct
from pathlib import Path
import numpy as np
from bedrock_surface_asset_export import FIELDS

F=np.float32
ROOT=Path(__file__).resolve().parent.parent

def fl(h): return struct.unpack('<f',struct.pack('<I',int(h,16)))[0]
def render():
    inv=json.loads((ROOT/'tests/bedrock_adjustment_assets_manifest.json').read_text())['biomes']
    text=(ROOT/'tests/bedrock_adjustment_noise_fixtures.h').read_text().split('adjustmentNoiseSamples[]')[1]
    samples={}
    for seed,x,y,z,value in re.findall(r'\{0x([0-9a-f]+)u,0x([0-9a-f]+)u,0x([0-9a-f]+)u,0x([0-9a-f]+)u,0x([0-9a-f]+)u\}',text):
        samples[(int(seed,16),fl(x),fl(y),fl(z))]=F(fl(value))
    materials=sorted({(m['name'],json.dumps(m['states'],sort_keys=True,separators=(',',':')))
        for biome in inv for rule in biome['adjustments'] for m in rule['materials'].values()})
    ids={m:i for i,m in enumerate(materials)}
    q=lambda x:json.dumps(x,ensure_ascii=True)
    lines=['/* Generated independently from the adjustment inventory and NumPy sample fixtures. */',
           'static const BedrockSurfaceNamedState adjustmentResolverStates[]={']
    lines += ['{{%s,%s},%d},'%(q(name),q(state),i) for (name,state),i in ids.items()]
    lines += ['};','static const struct { const char *biome; uint32_t seed; int x,y,z,sea,height,count;',
              '    BedrockSurfaceAdjustment expected[4]; } adjustmentResolverFixtures[]={']
    for biome in inv:
        candidates={(0,0,0)}
        for rule in biome['adjustments']:
            scale=F(rule.get('noise_frequency_scale',1))
            for p in ((1,2,3),(3,2,1),(-1,-1,-1),(2,3,1),(1,3,2)):
                xyz=tuple(int(round(float(F(v)/scale))) for v in p)
                if all(F(F(a)*scale)==F(b) for a,b in zip(xyz,p)): candidates.add(xyz)
        for seed in (1,42):
            for xyz in sorted(candidates):
                values=[]
                for rule in biome['adjustments']:
                    scale=F(rule.get('noise_frequency_scale',1))
                    key=(seed,*(float(F(F(a)*scale)) for a in xyz))
                    if key not in samples: break
                    values.append(samples[key])
                else:
                    for sea,height in ((32,128),(-10,64),(127,128)):
                        found=[]
                        for rule,v in zip(biome['adjustments'],values):
                            lo,hi=map(F,rule['noise_range'])
                            if not lo<=v<hi: continue
                            yr=rule.get('height_range')
                            mn,mx=(max(0,sea-3),min(height-1,sea+2)) if yr else (0,height-1)
                            states=[]
                            for key in FIELDS:
                                m=rule['materials'].get(key)
                                states.append('UINT32_MAX' if m is None else str(ids[(m['name'],json.dumps(m['states'],sort_keys=True,separators=(',',':')))]))
                            found.append('{%d,%d,{%s}}'%(mn,mx,','.join(states)))
                        if len(found)>4: raise ValueError('fixture capacity')
                        lines.append('{%s,%du,%d,%d,%d,%d,%d,%d,{%s}},'%(q(biome['biome']),seed,*xyz,sea,height,len(found),','.join(found) if found else '{0}'))
    return '\n'.join(lines+['};',''])

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check',action='store_true')
    args=parser.parse_args();target=ROOT/'tests/bedrock_adjustment_resolver_fixtures.h';data=render()
    if args.check:
        if target.read_text(encoding='ascii')!=data: raise ValueError('Resolver fixtures differ')
    else: target.write_text(data,encoding='ascii')
