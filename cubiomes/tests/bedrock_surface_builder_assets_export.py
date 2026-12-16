"""Extract installed surface component facts using decoded native hook mapping.

Only asset contributions are represented; later registry changes are separate.
"""
import argparse
import hashlib
import json
from pathlib import Path
from bedrock_surface_asset_export import document

COMPONENTS={'minecraft:surface_parameters':1,'minecraft:swamp_surface':3,
            'minecraft:frozen_ocean_surface':5,'minecraft:mesa_surface':65,
            'minecraft:nether_surface':8,'minecraft:the_end_surface':32,
            'minecraft:capped_surface':16}

def export(root):
    rows=[];hashes={};names=set()
    for path in sorted(root.glob('*.json')):
        raw=path.read_bytes();hashes[path.name]=hashlib.sha256(raw).hexdigest()
        biome=document(raw.decode('utf-8-sig'))['minecraft:biome'];name=biome['description']['identifier']
        if name in names:raise ValueError('Duplicate biome: '+name)
        names.add(name);mask=0;components=[]
        for key,flags in COMPONENTS.items():
            if key in biome['components']:mask|=flags;components.append(key)
        rows.append(dict(biome=name,mask=mask,components=components))
    if not rows:raise ValueError('No biome assets')
    table=['/* Installed vanilla asset contributions, not arbitrary registry overrides. */',
           'static const struct { const char *biome; uint32_t mask; } bedrockSurfaceAssetComponents[]={']
    table += ['{%s,UINT32_C(%d)},'%(json.dumps(r['biome']),r['mask']) for r in rows]
    table.append('};')
    return '\n'.join(table)+'\n',json.dumps(dict(asset_sha256=hashes,biomes=rows),indent=2,sort_keys=True)+'\n'

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--biomes',type=Path,required=True);p.add_argument('--table',type=Path,required=True)
    p.add_argument('--manifest',type=Path,required=True);p.add_argument('--check',action='store_true')
    a=p.parse_args();table,manifest=export(a.biomes)
    for path,data in ((a.table,table),(a.manifest,manifest)):
        if a.check:
            if path.read_text(encoding='ascii')!=data:raise ValueError('Saved output differs: '+str(path))
        else:path.write_text(data,encoding='ascii')
    print('Verified asset outputs.' if a.check else 'Wrote asset outputs.')
