"""Generate the runtime rule table from the hash-backed asset inventory."""
import argparse
import json
from pathlib import Path
from bedrock_surface_asset_export import FIELDS


def render(manifest):
    data=json.loads(manifest.read_text(encoding='ascii'))
    lines=['/* Generated from the pinned 1.18.30 adjustment asset inventory. */',
           'static const BedrockSurfaceAdjustmentRule bedrockAdjustmentRules[]={']
    q=lambda s:json.dumps(s,ensure_ascii=True)
    for biome in data['biomes']:
        for rule in biome['adjustments']:
            height=rule.get('height_range')
            if height is None: kind=0
            elif height==['variable.sea_level - 3','variable.sea_level + 2']: kind=1
            else: raise ValueError(f'Unknown height expression: {height!r}')
            materials=[]
            for key in FIELDS:
                m=rule['materials'].get(key)
                materials.append('{NULL,NULL}' if m is None else '{%s,%s}' %
                    (q(m['name']),q(json.dumps(m['states'],sort_keys=True,separators=(',',':')))))
            lo,hi=rule['noise_range']
            num=lambda x:format(float(x),'.17g')+'f' if '.' in format(float(x),'.17g') else format(float(x),'.17g')+'.0f'
            lines.append('{%s,%s,%s,%s,%d,{%s}},' % (q(biome['biome']),
                num(rule.get('noise_frequency_scale',1)),num(lo),num(hi),kind,','.join(materials)))
    lines.append('};')
    return '\n'.join(lines)+'\n'


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--check',action='store_true')
    a=p.parse_args()
    root=Path(__file__).resolve().parent.parent
    output=root/'tables/bedrock_surface_adjustments_1_18_30.h'
    data=render(root/'tests/bedrock_adjustment_assets_manifest.json')
    if a.check:
        if output.read_text(encoding='ascii')!=data: raise ValueError('Adjustment table differs')
    else: output.write_text(data,encoding='ascii')
