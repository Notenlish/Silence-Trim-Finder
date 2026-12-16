"""Extract installed Mesa component facts and hashes; no native execution."""
import argparse
import hashlib
import json
from pathlib import Path
from bedrock_surface_asset_export import document,FIELDS
from bedrock_capped_assets_export import material


def export(root):
    rows=[]
    for path in sorted(root.glob('*.json')):
        raw=path.read_bytes();b=document(raw.decode('utf-8-sig'))['minecraft:biome']
        c=b['components'].get('minecraft:mesa_surface')
        if c is None:continue
        if set(c)!=set(FIELDS+['sea_floor_depth','clay_material','hard_clay_material','bryce_pillars','has_forest']):
            raise ValueError('Unknown Mesa schema: '+path.name)
        if any(type(c[k]) is not bool for k in ('bryce_pillars','has_forest')):
            raise ValueError('Invalid Mesa flags')
        if type(c['sea_floor_depth']) is not int or not -32768<=c['sea_floor_depth']<=32767:
            raise ValueError('Invalid Mesa sea floor depth')
        facts=dict(c)
        for key in FIELDS+['clay_material','hard_clay_material']:facts[key]=material(c[key])
        rows.append(dict(biome=b['description']['identifier'],source=path.name,
                         sha256=hashlib.sha256(raw).hexdigest(),component=facts))
    if not rows or len({r['biome'] for r in rows})!=len(rows):raise ValueError('Missing/duplicate Mesa biomes')
    quote=lambda s:json.dumps(s,ensure_ascii=True)
    def ref(v):return '{%s,%s}'%(quote(v['name']),quote(json.dumps(v['states'],sort_keys=True,separators=(',',':'))))
    lines=['/* Factual installed Mesa component parameters. */',
           'static const BedrockMesaSurfaceParameters bedrockMesaParameters[]={']
    for row in rows:
        c=row['component']
        surface='{%s,%d,{%s}}'%(quote(row['biome']),c['sea_floor_depth'],','.join(ref(c[k]) for k in FIELDS))
        lines.append('{%s,%s,%s,%d,%d},'%(surface,ref(c['clay_material']),ref(c['hard_clay_material']),c['bryce_pillars'],c['has_forest']))
    return '\n'.join(lines+['};','']),json.dumps(dict(biomes=rows),indent=2,sort_keys=True)+'\n'


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--biomes',type=Path,required=True)
    p.add_argument('--table',type=Path,required=True);p.add_argument('--manifest',type=Path,required=True)
    p.add_argument('--check',action='store_true');a=p.parse_args();table,manifest=export(a.biomes)
    for path,data in ((a.table,table),(a.manifest,manifest)):
        if a.check:
            if path.read_text(encoding='ascii')!=data:raise ValueError('Saved Mesa facts differ: '+str(path))
        else:path.write_text(data,encoding='ascii')
    print('Verified Mesa asset facts.' if a.check else 'Wrote Mesa asset facts.')
