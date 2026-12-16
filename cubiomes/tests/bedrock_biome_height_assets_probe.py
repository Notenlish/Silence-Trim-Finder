"""Inspect installed biome height components without executing game code.

Reports per-file hashes and decoded fields, not copied asset documents.
Asset identity is recorded separately from the pinned executable identity.
"""
import argparse
import collections
import hashlib
import json
from pathlib import Path
import re
import struct

# Numeric facts decoded from pinned native parser 0x2face00's static map
# initializer 0x2fad3af..0x2fad830; pair field application remains to trace.
PRESETS = {
    'default': (.1,.2), 'default_mutated': (.2,.4), 'river': (-.5,0),
    'ocean': (-1,.1), 'deep_ocean': (-1.8,.1), 'lowlands': (.125,.05),
    'taiga': (.2,.2), 'mountains': (.45,.3), 'highlands': (1.5,.025),
    'extreme': (1,.5), 'less_extreme': (.8,.4), 'beach': (0,.025),
    'stone_beach': (.1,.8), 'mushroom': (.2,.3), 'swamp': (-.2,.1),
}


def float_pair(pair):
    return [struct.unpack('<f',struct.pack('<f',v))[0] for v in pair]


def load_jsonc(raw):
    text = raw.decode('utf-8-sig')
    # Preserve strings (including comment-like contents) on both passes.
    strings = r'"(?:\\.|[^"\\])*"'
    text = re.sub(strings+r'|//[^\r\n]*|/\*.*?\*/',
                  lambda m: m[0] if m[0].startswith('"') else ' ', text,
                  flags=re.S)
    text = re.sub(strings+r'|,\s*(?=[}\]])',
                  lambda m: m[0] if m[0].startswith('"') else '', text)
    return json.loads(text)


def inspect(root):
    files = sorted(root.glob('*.json'))
    if not files:
        raise ValueError('No biome JSON files found')
    digest = hashlib.sha256()
    rows = []
    types = collections.Counter()
    for path in files:
        raw = path.read_bytes()
        digest.update(path.name.encode('utf-8')+b'\0'+raw)
        biome = load_jsonc(raw).get('minecraft:biome', {})
        height = biome.get('components', {}).get('minecraft:overworld_height')
        if height is None:
            continue
        if 'noise_type' in height:
            types[height['noise_type']] += 1
        rows.append(dict(file=path.name, sha256=hashlib.sha256(raw).hexdigest(),
                         identifier=biome['description']['identifier'],
                         height=height,
                         native_preset_pair=(float_pair(PRESETS[height['noise_type']])
                             if height.get('noise_type') in PRESETS else None)))
    return dict(file_count=len(files), aggregate_sha256=digest.hexdigest(),
                component_count=len(rows), noise_types=dict(sorted(types.items())),
                biomes=rows,
                native_preset_source='Pinned parser 0x2fad3af..0x2fad830; manually decoded numeric facts.',
                limits='Asset/preset fields only; native numeric IDs, precedence and field application not established.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    args = parser.parse_args()
    print(json.dumps(inspect(args.root), indent=2))
