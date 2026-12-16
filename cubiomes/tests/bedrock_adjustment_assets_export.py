"""Inventory factual installed adjustment rules, preserving omissions/order.

Omitted noise scale/height endpoints are deliberately not inferred here.
This manifest is evidence, not a runtime adjustment resolver.
"""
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
        component=b['components'].get('minecraft:surface_material_adjustments')
        if component is None:continue
        if set(component)!={'adjustments'} or not isinstance(component['adjustments'],list):
            raise ValueError('Unknown adjustment component: '+path.name)
        rules=[]
        for item in component['adjustments']:
            if set(item)-{'materials','noise_frequency_scale','noise_range','height_range'}:
                raise ValueError('Unknown adjustment rule: '+path.name)
            if not item.get('materials') or set(item['materials'])-set(FIELDS):
                raise ValueError('Unknown adjustment material: '+path.name)
            rule=dict(item);rule['materials']={k:material(v) for k,v in item['materials'].items()}
            if 'noise_range' in rule:
                v=rule['noise_range']
                if not isinstance(v,list) or len(v)!=2 or any(type(x) not in (int,float) for x in v) or v[0]>v[1]:
                    raise ValueError('Invalid noise range')
            if 'noise_frequency_scale' in rule and type(rule['noise_frequency_scale']) not in (int,float):
                raise ValueError('Invalid noise scale')
            rules.append(rule)
        rows.append(dict(biome=b['description']['identifier'],source=path.name,
            sha256=hashlib.sha256(raw).hexdigest(),adjustments=rules))
    if len(rows)!=17 or sum(len(r['adjustments']) for r in rows)!=32:
        raise ValueError('Expected17biomes/32orderedrules in pinned assets')
    return json.dumps(dict(biomes=rows),sort_keys=True,indent=2)+'\n'


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--biomes',type=Path,required=True)
    p.add_argument('--manifest',type=Path,required=True);p.add_argument('--check',action='store_true')
    a=p.parse_args();data=export(a.biomes)
    if a.check:
        if a.manifest.read_text(encoding='ascii')!=data:raise ValueError('Adjustment inventory differs')
    else:a.manifest.write_text(data,encoding='ascii')
    print('Verified adjustment inventory.' if a.check else 'Wrote adjustment inventory.')
