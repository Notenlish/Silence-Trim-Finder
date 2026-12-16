"""Extract factual surface parameters from pinned installed biome assets.

Supports JSON comments and trailing commas, without changing quoted strings.
Only material facts are emitted; no game executable or asset blobs are copied.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re


def document(text):
    tokens=r'"(?:\\.|[^"\\])*"|//[^\r\n]*|/\*.*?\*/|,\s*(?=[}\]])'
    return json.loads(re.sub(tokens,lambda m:m[0] if m[0].startswith('"') else '',text,flags=re.S))


FIELDS=['top_material','mid_material','sea_floor_material','foundation_material','sea_material']


def extract(root):
    rows=[]; manifest={}
    for path in sorted(root.glob('*.json')):
        raw=path.read_bytes();manifest[path.name]=hashlib.sha256(raw).hexdigest()
        biome=document(raw.decode('utf-8-sig'))['minecraft:biome']
        components=biome['components']
        sources=[(k,components[k]) for k in ('minecraft:surface_parameters',
                 'minecraft:frozen_ocean_surface','minecraft:swamp_surface',
                 'minecraft:mesa_surface') if k in components]
        if len(sources)>1: raise ValueError(f'Ambiguous surface parameters in {path.name}')
        if not sources: continue
        component,params=sources[0]
        extra={'bryce_pillars','clay_material','hard_clay_material','has_forest'} if component=='minecraft:mesa_surface' else set()
        if set(params)!=set(FIELDS+['sea_floor_depth'])|extra:
            raise ValueError(f'Unexpected surface fields in {path.name}')
        materials=[]
        for field in FIELDS:
            value=params[field]
            if isinstance(value,str): name,states=value,{}
            elif isinstance(value,dict) and set(value)<= {'name','states'}:
                name,states=value['name'],value.get('states',{})
            else: raise ValueError(f'Unsupported material {value!r}')
            if not isinstance(name,str) or not isinstance(states,dict): raise ValueError('Invalid material')
            materials.append((name,json.dumps(states,sort_keys=True,separators=(',',':'))))
        depth=params['sea_floor_depth']
        if type(depth)!=int or not -32768<=depth<=32767: raise ValueError('Invalid depth')
        rows.append((biome['description']['identifier'],depth,materials))
    if len({row[0] for row in rows})!=len(rows): raise ValueError('Duplicate biome')
    return rows,manifest


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--biomes',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--manifest',type=Path,required=True)
    parser.add_argument('--check',action='store_true',help='Verify saved table and manifest without writing')
    args=parser.parse_args();rows,manifest=extract(args.biomes)
    quote=lambda s:json.dumps(s,ensure_ascii=True)
    lines=['/* Factual installed Bedrock1.18.30 surface material parameters. */',
           'static const BedrockSurfaceParameters bedrockSurfaceParameters[] = {']
    for name,depth,materials in rows:
        lines.append('{%s,%d,{%s}},'%(quote(name),depth,','.join('{%s,%s}'%(quote(n),quote(s)) for n,s in materials)))
    lines.append('};')
    header='\n'.join(lines)+'\n'
    provenance=json.dumps({'asset_sha256':manifest,'surface_biome_count':len(rows)},indent=2,sort_keys=True)+'\n'
    if args.check:
        if args.output.read_text(encoding='ascii')!=header: raise ValueError('Saved surface table differs from assets')
        if args.manifest.read_text(encoding='ascii')!=provenance: raise ValueError('Biome asset provenance changed')
    else:
        args.output.write_text(header,encoding='ascii')
        args.manifest.write_text(provenance,encoding='ascii')
    print(json.dumps({'files':len(manifest),'surface_biomes':len(rows),'materials':sorted({m[0] for _,_,ms in rows for m in ms})}))
