"""Extract installed steep mountain surface facts and source hashes."""
import argparse
import hashlib
import json
from pathlib import Path
from bedrock_surface_asset_export import document
from bedrock_capped_assets_export import material


def export(root):
    rows=[];flags=('north_slopes','south_slopes','west_slopes','east_slopes')
    for path in sorted(root.glob('*.json')):
        raw=path.read_bytes();biome=document(raw.decode('utf-8-sig'))['minecraft:biome']
        mountain=biome['components'].get('minecraft:mountain_parameters',{})
        steep=mountain.get('steep_material_adjustment')
        if steep is None:continue
        if not isinstance(steep,dict) or 'material' not in steep or set(steep)-set(flags+('material',)):
            raise ValueError('Unsupported steep material schema: '+path.name)
        if any(type(steep.get(k,False)) is not bool for k in flags):
            raise ValueError('Invalid slope flags: '+path.name)
        rows.append(dict(biome=biome['description']['identifier'],source=path.name,
            sha256=hashlib.sha256(raw).hexdigest(),material=material(steep['material']),
            directions={k:steep.get(k,False) for k in flags}))
    if len(rows)!=4 or len({r['biome'] for r in rows})!=len(rows):
        raise ValueError('Expected four unique vanilla steep definitions')
    quote=lambda s:json.dumps(s,ensure_ascii=True)
    lines=['/* Factual installed mountain steep-material parameters; omitted flags default false. */',
        'static const BedrockSteepSurfaceParameters bedrockSteepParameters[]={']
    for row in rows:
        m=row['material']
        lines.append('{%s,{%s,%s},{%s}},'%(quote(row['biome']),quote(m['name']),
            quote(json.dumps(m['states'],sort_keys=True,separators=(',',':'))),
            ','.join(str(int(row['directions'][k])) for k in flags)))
    return '\n'.join(lines+['};','']),json.dumps(dict(biomes=rows),sort_keys=True,indent=2)+'\n'


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('biomes','table','manifest'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--check',action='store_true');args=parser.parse_args()
    table,manifest=export(args.biomes)
    for path,data in ((args.table,table),(args.manifest,manifest)):
        if args.check:
            if path.read_text(encoding='ascii')!=data:raise ValueError('Steep facts differ: '+str(path))
        else:path.write_text(data,encoding='ascii')
    print('Verified steep surface asset facts.' if args.check else 'Wrote steep surface asset facts.')
