"""Read-only inventory of installed biome temperature facts, not registry parity.

Output includes file hashes and decoded numeric facts, never full asset blobs.
No inferred frozen-modifier flag: specialized surface names alone do not prove it.
"""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct
from bedrock_surface_asset_export import document


def inspect(root):
    rows=[];digest=hashlib.sha256();identifiers=set()
    for path in sorted(root.glob('*.json')):
        raw=path.read_bytes();digest.update(path.name.encode()+b'\0'+raw)
        biome=document(raw.decode('utf-8-sig'))['minecraft:biome']
        name=biome['description']['identifier']
        if name in identifiers: raise ValueError('Duplicate identifier: '+name)
        identifiers.add(name)
        components=biome['components'];climate=components.get('minecraft:climate')
        value=None if climate is None else climate.get('temperature')
        if value is not None and (type(value) not in (int,float) or not math.isfinite(value)):
            raise ValueError('Invalid temperature: '+name)
        bits=None if value is None else struct.unpack('<I',struct.pack('<f',value))[0]
        rows.append(dict(identifier=name,file=path.name,sha256=hashlib.sha256(raw).hexdigest(),
                         temperature=value,temperature_bits=None if bits is None else f'{bits:08x}',
                         surface_components=sorted(k for k in components if 'surface' in k)))
    if not rows: raise ValueError('No biome JSON assets')
    return dict(asset_count=len(rows),aggregate_sha256=digest.hexdigest(),
                explicit_temperature_count=sum(r['temperature'] is not None for r in rows),
                limits='Asset facts only; native application, overrides, and frozen modifier unresolved.',
                biomes=rows)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--biomes',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--table',type=Path)
    args=parser.parse_args()
    facts=inspect(args.biomes)
    args.output.write_text(json.dumps(facts,indent=2,sort_keys=True)+'\n',encoding='ascii')
    if args.table:
        lines=['/* Factual installed 1.18.30 biome climate temperatures. */',
               'static const struct { const char *biome; uint32_t bits; } bedrockBiomeTemperatures[]={']
        for row in facts['biomes']:
            if row['temperature_bits'] is None: raise ValueError('Missing explicit temperature')
            lines.append('{%s,UINT32_C(0x%s)},'%(json.dumps(row['identifier']),row['temperature_bits']))
        lines.append('};')
        args.table.write_text('\n'.join(lines)+'\n',encoding='ascii')
