"""Reference-guided height audit and conditional mineshaft population replay.

NumPy only; no executable, game files or reference checkout needed. Environment
assumptions are reported explicitly, rather than treating a matching exit as
proof of general placement. Rail checks include saved air cells, not just rails.
"""
import json
import hashlib
import struct
from pathlib import Path

import numpy as np


def read(name):
    return json.loads(Path(__file__).with_name(name).read_text())


def audit_height(fixture, margin):
    audit = fixture['height_audit']
    # Native constructors: mineshaft 0x337f57f, stronghold 0x33df2c6.
    base = audit['aggregate_height'] - 64 + 5
    limit = 63 - margin
    top = base + (audit['height_raw_word'] % (limit - base) if base < limit else 0)
    assert top == audit['native_aggregate_top']
    correction = top - audit['reference_aggregate_top']
    assert correction == audit['derived_correction']
    return correction


def main():
    mine = read('bedrock_mineshaft_overlap_observation.json')
    strong = read('bedrock_stronghold_overlap_observation.json')
    strong_shift = audit_height(strong, 5)
    mine_shift = audit_height(mine, 10)
    assert strong_shift == strong['inferred_vertical_shift']
    assert mine['reference_corridor_floor_y'] + mine_shift == mine['inferred_corridor_floor_y']
    rows = mine['placement_checks']['roof_rows']
    assert len(rows) == 4
    roofs = [not any(b['name'] == 'minecraft:air' for b in row['blocks']) for row in rows]
    assert roofs == [False, False, True, True]
    maps = {tuple(m['chunk']): m for m in mine['placement_checks']['height_maps']}
    assert set(maps) == {(-158, 89), (-157, 89)}
    for m in maps.values():
        assert m['count'] == 256
        prefix = struct.pack('<256h', *([m['uniform_value']] * 256))
        assert hashlib.sha256(prefix).hexdigest() == m['height_prefix_sha256']

    raw = np.random.RandomState(strong['population_seed']).randint(
        0, 2**32, size=3068, dtype=np.uint32)
    assert int(raw[2948]) >> 1 == 554390494
    cursor = 2949
    stages = []

    def skip(name, draws):
        nonlocal cursor
        stages.append({'stage': name, 'entry': cursor, 'draws': draws})
        cursor += draws

    # Four-section rail corridor, no spider interior. All roof results come
    # from saved rows, including the neighboring chunk's air cell. Height
    # checks below use the actual saved tag-0x2b maps, assuming the chunks are
    # loaded and these surface maps remain unchanged during placement.
    skip('ceiling', 4 * 15)
    web_rolls = []
    eligible_web_checks = 0
    for section, roof in enumerate(roofs):
        assert rows[section]['x'] == -2507 - (2 + 5 * section)
        draws = 0
        if roof:
            draws = 1 + (2 if int(raw[cursor]) % 4 else 0)
        skip(f'support_{section}', draws)
        # Call arguments at 0x3381ada..0x3381bff, then helper 0x3381300
        # subtracts one from its supplied Z for the target write.
        for i, (x, dz, chance) in enumerate([
                (0, -1, .1), (2, -2, .1), (0, 0, .1), (2, 0, .1),
                (0, -3, .05), (2, -3, .05), (0, 1, .05), (2, 1, .05)]):
            # The height test probes supplied local Z, one beyond the target
            # Z used by the web writer. Its probe Y is localY+1, hence -5.
            probe_x = -2507 - (2 + 5 * section + dz + 1)
            column = maps[(probe_x // 16, (1434 + x) // 16)]['uniform_value']
            assert -5 - (-64) < column
            eligible_web_checks += 1
            value = np.float32(int(raw[cursor + i]) / 2**32)
            pos = (-2507 - (2 + 5 * section + dz), -6, 1434 + x)
            if value < np.float32(chance) and -2528 <= pos[0] <= -2513:
                web_rolls.append(pos)
        skip(f'web_attempts_{section}', 8)
    web_cells = {tuple(cell['pos']): cell['name'] for cell in
                 mine['placement_checks']['successful_web_roll_cells']}
    assert set(web_rolls) == set(web_cells)
    # The inherited block writer calls the mineshaft override at 0x337fef0.
    # Existing piece material +0x40 (top planks) rejects replacement at
    # 0x337ff65..0x337ff74. Preserve/check the initially apparent mismatch.
    assert web_cells[(-2524, -6, 1436)] == 'minecraft:planks'
    assert {pos for pos in web_rolls if web_cells[pos] != 'minecraft:planks'} == {
        tuple(cell['pos']) for cell in mine['observed_blocks']
        if cell['name'] == 'minecraft:web'}
    assert cursor == 3047
    cells = {tuple(cell['pos']): cell for cell in mine['placement_checks']['rail_cells']}
    assert len(cells) == 14
    matches = 0
    # Local Z increases toward decreasing world X for rotation 3. Before this
    # segment, six floor reads return AIR by native 0x2e22d7b..0x2e22da8,
    # without consulting the neighboring chunk. This is not an assumption
    # that the neighboring terrain is air.
    out_of_bounds = 0
    for z in range(20):
        pos = (-2507 - z, -8, 1435)
        if not -2528 <= pos[0] <= -2513:
            out_of_bounds += 1
            continue
        cell = cells[pos]
        assert cell['below'] == 'minecraft:deepslate'
        value = np.float32(int(raw[cursor]) / 2**32)
        expected = 'minecraft:rail' if value < np.float32(.7) else 'minecraft:air'
        assert cell['name'] == expected, (pos, cursor, expected, cell['name'])
        matches += 1
        skip(f'rail_z_{z}', 1)
    assert cursor == 3061
    assert int(raw[3065]) % 10 >= 5
    assert int(raw[3066]) >> 1 == 1152557260
    print(json.dumps({
        'derived_height_corrections': {'stronghold': strong_shift, 'mineshaft': mine_shift},
        'population_entry': 2949, 'conditional_exit': cursor,
        'conditional_draws': cursor - 2949, 'saved_rail_and_air_matches': matches,
        'saved_web_matches': 2, 'web_rolls_blocked_by_support_planks': 1,
        'saved_roof_rows_checked': len(rows),
        'height_map_web_checks': eligible_web_checks,
        'native_out_of_bounds_rail_reads': out_of_bounds,
        'stages': stages,
        'unresolved': ['placement-time chunk availability and height-map stability',
                       'independent native layout construction/order'],
    }, indent=2))


if __name__ == '__main__':
    main()
