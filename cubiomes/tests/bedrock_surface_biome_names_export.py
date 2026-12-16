"""Invert audited native climate-factory biome identities to public IDs.

These are vanilla default identities, not custom registry or runtime IDs.
"""
import argparse
from pathlib import Path
from bedrock_native_probe import NativePE
from bedrock_biome_parameters_probe import factory_entries


def render(exe):
    pairs={(e['public_biome_symbol'],e['default_biome_name']) for e in factory_entries(NativePE(exe))}
    names={}
    for symbol,name in pairs:
        if symbol in names and names[symbol]!=name:
            raise ValueError(f'Ambiguous public biome {symbol}: {names[symbol]}, {name}')
        names[symbol]=name
    if len(names)!=50: raise ValueError(f'Expected 50 identities, got {len(names)}')
    rows=['/* Generated from audited native default climate biome registrations. */',
          'static const struct { int id; const char *name; } bedrockSurfaceBiomeNames[]={']
    rows += ['{%s,"%s"},'%(symbol,name) for symbol,name in sorted(names.items())]
    return '\n'.join(rows+['};',''])


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',required=True);p.add_argument('--check',action='store_true')
    args=p.parse_args();out=Path(__file__).resolve().parent.parent/'tables/bedrock_surface_biome_names_1_18_30.h'
    data=render(args.exe)
    if args.check:
        if out.read_text(encoding='ascii')!=data: raise ValueError('Biome names differ')
    else: out.write_text(data,encoding='ascii')
