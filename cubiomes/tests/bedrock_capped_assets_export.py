"""Extract capped component facts from installed 1.18.30 biome JSON.

List order here is asset order. Native parser/registry transformation must be
verified separately before treating it as runtime seed assignment order.
No executable or whole asset is copied into the repository.
"""
import argparse
import hashlib
import json
from pathlib import Path
from bedrock_surface_asset_export import document


def material(value):
    if isinstance(value, str):
        name, states = value, {}
    elif isinstance(value, dict) and set(value) <= {'name', 'states'}:
        name, states = value['name'], value.get('states', {})
    else:
        raise ValueError('Unsupported material')
    if not isinstance(name, str) or not name or not isinstance(states, dict):
        raise ValueError('Invalid material')
    return dict(name=name, states=states)


def export(root):
    rows = []
    allowed = {'floor_materials', 'ceiling_materials', 'sea_material',
               'foundation_material', 'beach_material'}
    for path in sorted(root.glob('*.json')):
        raw = path.read_bytes()
        biome = document(raw.decode('utf-8-sig'))['minecraft:biome']
        component = biome['components'].get('minecraft:capped_surface')
        if component is None:
            continue
        if set(component) - allowed:
            raise ValueError('Unknown capped fields in ' + path.name)
        fields = {}
        for key, value in component.items():
            if key.endswith('_materials'):
                if not isinstance(value, list):
                    raise ValueError('Expected material array')
                fields[key] = [material(v) for v in value]
            else:
                fields[key] = material(value)
        rows.append(dict(biome=biome['description']['identifier'],
                         source=path.name, sha256=hashlib.sha256(raw).hexdigest(),
                         component=fields))
    if not rows or len({r['biome'] for r in rows}) != len(rows):
        raise ValueError('Missing or duplicate capped biomes')
    return json.dumps(dict(order='asset array order; runtime order audited separately',
                           biomes=rows), indent=2, sort_keys=True) + '\n'


def table(manifest):
    quote = lambda s: json.dumps(s, ensure_ascii=True)
    def ref(value):
        if value is None:
            return '{NULL,NULL}'
        return '{%s,%s}' % (quote(value['name']), quote(json.dumps(
            value['states'], sort_keys=True, separators=(',', ':'))))
    lines = ['/* Installed vanilla capped facts in native array visitation order. */',
             'static const BedrockCappedSurfaceParameters bedrockCappedParameters[]={']
    for row in json.loads(manifest)['biomes']:
        c = row['component']
        floor, ceiling = c.get('floor_materials', []), c.get('ceiling_materials', [])
        if len(floor)>2 or len(ceiling)>2:
            raise ValueError('Vanilla capped table capacity exceeded')
        arrays = ['{%s}' % ','.join(ref(v) for v in a+[None]*(2-len(a)))
                  for a in (floor, ceiling)]
        lines.append('{%s,%d,%d,%s,%s,%s,%s,%s},' % (
            quote(row['biome']), len(floor), len(ceiling), *arrays,
            ref(c.get('sea_material')), ref(c.get('foundation_material')),
            ref(c.get('beach_material'))))
    return '\n'.join(lines+['};'])+'\n'


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--biomes', type=Path, required=True)
    parser.add_argument('--manifest', type=Path, required=True)
    parser.add_argument('--check', action='store_true')
    parser.add_argument('--table', type=Path)
    args = parser.parse_args()
    output = export(args.biomes)
    if args.check:
        if args.manifest.read_text(encoding='ascii') != output:
            raise ValueError('Saved capped facts differ from installed assets')
    else:
        args.manifest.write_text(output, encoding='ascii')
    if args.table:
        generated = table(output)
        if args.check:
            if args.table.read_text(encoding='ascii') != generated:
                raise ValueError('Saved capped table differs')
        else:
            args.table.write_text(generated, encoding='ascii')
    print('Verified capped asset facts.' if args.check else 'Wrote capped asset facts.')
