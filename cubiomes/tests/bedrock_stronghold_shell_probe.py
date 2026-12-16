"""Check native SHCH shell draws against independently saved stone variants.

Requires NumPy, but no game, world database or TEMP files. Entry and origin
are inferred inputs, not a world-to-piece predictor. Only surviving observed
stone blocks are checked; this does not simulate doors, clipping or overwrites.
"""
import json
from pathlib import Path

import numpy as np


def main():
    fixture = json.loads(Path(__file__).with_name(
        'bedrock_stronghold_shell_observation.json').read_text())
    entry = fixture['inferred_entry_word']
    chest = fixture['chest']
    raw = np.random.RandomState(fixture['population_seed']).randint(
        0, 2**32, size=chest['word'] + 1, dtype=np.uint32)
    observed = {tuple(row[:3]): row[3] for row in fixture['observed_stones']}
    assert len(observed) == len(fixture['observed_stones'])
    origin = fixture['inferred_origin']
    predicted = {}
    cursor = entry
    # Native 0x33e1ed0..0x33e1f56: Y outer, X middle, Z inner.
    for y in range(5):
        for x in range(5):
            for z in range(7):
                if y not in (0, 4) and x not in (0, 4) and z not in (0, 6):
                    continue  # Native selector returns air without drawing.
                value = np.float32(int(raw[cursor]) / 2**32)
                cursor += 1
                variant = ('cracked' if value < np.float32(.2) else
                           'mossy' if value < np.float32(.5) else
                           'infested' if value < np.float32(.55) else 'default')
                predicted[(origin[0] + x, origin[1] + y, origin[2] + z)] = variant
    assert cursor - entry == 130
    assert cursor == chest['word']
    assert int(raw[cursor]) >> 1 == chest['loot_seed']
    mismatches = {str(pos): [actual, predicted.get(pos)]
                  for pos, actual in observed.items() if predicted.get(pos) != actual}
    assert not mismatches, mismatches
    print(json.dumps({'shell_entry_word': entry, 'boundary_draws': cursor - entry,
                      'observed_stones_matched': len(observed),
                      'chest_seed_word': cursor, 'chest_seed': chest['loot_seed'],
                      'limitation': fixture['limitation']}, indent=2))


if __name__ == '__main__':
    main()
