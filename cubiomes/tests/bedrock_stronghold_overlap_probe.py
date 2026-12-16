"""Compare a reference-guided stronghold sequence with independent saved stones.

NumPy only; no game or external checkout required. Optionally replay geometry
exported by the local C builder. This retains four raw shell differences and
checks the native door-frame overwrite separately.
"""
import json
import argparse
from pathlib import Path

import numpy as np


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--model-layout', type=Path,
                        help='JSON from bedrock_stronghold_layout_tests --overlap-layout')
    args = parser.parse_args()
    fixture = json.loads(Path(__file__).with_name(
        'bedrock_stronghold_overlap_observation.json').read_text())
    raw = np.random.RandomState(fixture['population_seed']).randint(
        0, 2**32, size=3068, dtype=np.uint32)
    pieces = {p['layout_index']: p for p in fixture['reference']['pieces']}
    model = None
    if args.model_layout:
        model = json.loads(args.model_layout.read_text())
        assert model['world_seed'] == 1 and model['start_chunk'] == [-158, 85]
        assert model['eligibility_initialized'] is True
        assert model['construction_seed'] == 1870958366 and model['skip'] == 1
        assert model['count'] == fixture['reference']['layout_piece_count']
        assert len(model['pieces']) == model['count']
        local_pieces = {p['layout_index']: p for p in model['pieces']}
        assert len(local_pieces) == model['count']
        assert set(local_pieces) == set(range(model['count']))
        intersecting = []
        for index, local in local_pieces.items():
            a, _, c, d, _, f = local['bounds']
            if d >= -2528 and a <= -2513 and f >= 1424 and c <= 1439:
                intersecting.append(index)
        assert intersecting == list(pieces)
        derived_cursor = 0
        for index in intersecting:
            local = local_pieces[index]
            assert local['shell_entry'] == derived_cursor
            derived_cursor += local['draws']
        assert derived_cursor == model['population_draws'] == 2949
        for index, reference in pieces.items():
            local = local_pieces[index]
            assert local['name'] == reference['name']
            assert local['rotation'] == reference['rotation'] and local['data'] == reference['data']
            bounds = list(reference['bounds'])
            for axis in [1, 4]:
                bounds[axis] += fixture['inferred_vertical_shift']
            assert local['bounds'] == bounds
    extra_eyes = fixture['native_portal_eye_draws_missing_from_reference_count']
    height = fixture['height_audit']
    base = height['aggregate_height'] - 64 + 5
    top = base + height['height_raw_word'] % (63 - 5 - base)
    assert top == height['native_aggregate_top']
    assert top - height['reference_aggregate_top'] == fixture['inferred_vertical_shift']
    assert extra_eyes == 12
    assert fixture['reference']['reference_total_draws'] + extra_eyes == 2949
    results = []
    for shell in fixture['observed_piece_shells']:
        piece = pieces[shell['layout_index']]
        expected_entry = piece['reference_entry_word']
        if piece['name'] != 'PortalRoom':
            expected_entry += extra_eyes
        assert shell['inferred_entry_word'] == expected_entry
        if model:
            piece = local_pieces[shell['layout_index']]
            assert (piece['entrance_roll'] == 2) == shell['inferred_wooden_door_entrance']
            a, b, c, d, _, f = piece['bounds']
        else:
            a, b, c, d, _, f = piece['bounds']
            b += fixture['inferred_vertical_shift']
        sx, sy, sz = shell['shell_dimensions']
        cursor = piece['shell_entry'] if model else shell['inferred_entry_word']
        if model:
            assert piece['shell_entry'] == shell['inferred_entry_word']
            assert piece['shell_size'] == [sx, sy, sz]
            assert len(piece['stones']) == sx * sy * sz
        predicted = {}
        for y in range(sy):
            for x in range(sx):
                for z in range(sz):
                    if x not in (0, sx - 1) and y not in (0, sy - 1) and z not in (0, sz - 1):
                        continue
                    value = np.float32(int(raw[cursor]) / 2**32)
                    cursor += 1
                    variant = ('cracked' if value < np.float32(.2) else
                               'mossy' if value < np.float32(.5) else
                               'infested' if value < np.float32(.55) else 'default')
                    if model:
                        native = piece['stones'][(y * sx + x) * sz + z]
                        assert native in (1, 2, 3, 4)
                        from_model = {1: 'default', 2: 'cracked', 3: 'mossy', 4: 'infested'}[native]
                        assert from_model == variant
                        variant = from_model
                    rot = piece['rotation']
                    if rot == 0:
                        wx, wz = a + x, f - z
                    elif rot == 1:
                        wx, wz = a + z, c + x
                    elif rot == 2:
                        wx, wz = a + x, c + z
                    else:
                        assert rot == 3
                        wx, wz = d - z, c + x
                    predicted[(wx, b + y, wz)] = variant
        if model:
            eyes = torches = 0
            webs = [0] * 9
            details = []
            def as_float(word):
                return np.float32(int(raw[word]) / 2**32)
            if piece['name'] == 'PortalRoom':
                for i in range(108):
                    value = as_float(cursor + i)
                    details.append(2 if value < np.float32(.2) else
                                   3 if value < np.float32(.5) else
                                   4 if value < np.float32(.55) else 1)
                cursor += 108
                eyes = sum(1 << i for i in range(12) if as_float(cursor + i) > np.float32(.9))
                cursor += 12
            if piece['name'] == 'Library':
                for i in range(520):
                    if as_float(cursor + i) <= np.float32(.07):
                        webs[i // 64] |= 1 << (i % 64)
                cursor += 520
            if piece['name'] == 'Corridor':
                torches = sum(1 << i for i in range(4) if as_float(cursor + i) < np.float32(.1))
                cursor += 4
            assert piece['detail_stones'] == details
            assert piece['web_mask'] == webs and piece['eye_mask'] == eyes
            assert piece['torch_mask'] == torches
            assert piece['chest_mask'] == (1 if piece['layout_index'] == 89 else 0)
            loot = [0, 0]
            for i in range(2):
                if piece['chest_mask'] & (1 << i):
                    loot[i] = int(raw[cursor]) >> 1
                    cursor += 1
            assert piece['loot_seeds'] == loot
            assert cursor == piece['shell_entry'] + piece['draws']
        observed = {tuple(row[:3]): row[3] for row in shell['observed_stones']}
        assert len(observed) == len(shell['observed_stones'])
        mismatches = {pos for pos, actual in observed.items() if predicted.get(pos) != actual}
        retained = {tuple(pos) for pos in shell['raw_shell_mismatch_positions']}
        assert mismatches == retained, (piece['name'], sorted(mismatches), sorted(retained))
        if shell['inferred_wooden_door_entrance']:
            # This captured turn has rotation 1. Native door helper 0x33e0d15
            # writes a seven-block ordinary stone-brick frame after shell RNG.
            assert piece['rotation'] == 1
            door_positions = {tuple(row[:3]) for row in fixture['observed_wooden_door']}
            assert door_positions == {(a, b + 1, c + 2), (a, b + 2, c + 2)}
            for x, y in [(1, 1), (1, 2), (1, 3), (2, 3), (3, 1), (3, 2), (3, 3)]:
                predicted[(a, b + y, c + x)] = 'default'
        remaining = {pos for pos, actual in observed.items() if predicted.get(pos) != actual}
        assert not remaining, (piece['name'], sorted(remaining))
        results.append({'piece': piece['name'], 'entry_word': shell['inferred_entry_word'],
                        'matches': len(observed), 'raw_shell_differences': len(mismatches),
                        'unresolved_mismatches': len(remaining)})
    assert int(raw[2948]) >> 1 == 554390494
    print(json.dumps({'pieces': results, 'matches': sum(p['matches'] for p in results),
                      'layout_source': 'local C builder' if model else 'retained reference fixture',
                      'unresolved_mismatches': sum(p['unresolved_mismatches'] for p in results),
                      'limitation': ('Local C selected-start layout from world seed with initialized eligibility; '
                                     'population entries are derived by executing intersecting piece stages. '
                                     'The native wooden-door choice also matches the saved doorway. '
                                     'Chest success, eligibility state and earlier-structure absence are conditional; '
                                     'broad native layout and world-to-placement parity remain unproven.'
                                     if model else fixture['limitation'])}, indent=2))


if __name__ == '__main__':
    main()
