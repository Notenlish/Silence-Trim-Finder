"""Read native climate intervals and the default factory's ordered passes.

Static inspection only. Requires the externally installed, hash-pinned client;
does not execute its code. Prints decoded numeric evidence, not binary assets.
Pass addresses were traced in factory 0x3356b20. Traced registry defaults do
not establish custom overrides or numeric runtime IDs.
"""
import argparse
import json
import struct
from bedrock_native_probe import NativePE, EXPECTED_SHA256


def interval(pe, rva):
    low, high = struct.unpack_from('<qq', pe.data, pe.offset(rva))
    if low > high:
        raise ValueError(f'Invalid interval at {rva:#x}')
    return [low, high]


def initial_registry(pe):
    """Default object names traced through latest saves in 0x321a8d0.

    Rows record slot, name bytes, creation call, object save, conditional slot
    store. They establish the vanilla default identity, not a custom registry
    override or the numeric runtime ID. The name length is explicit because
    the native string may be assembled from several unaligned loads.
    """
    rows = [
        (0x53d1550, 'mushroom_island', 0x42f0458, 0x321b2c7, 0x321b2e7, 0x321b630),
        (0x53d1458, 'ocean', 0x42f0568, 0x321c0b4, 0x321c0d4, 0x321c64a),
        (0x53d1460, 'deep_ocean', 0x42f0570, 0x321c144, 0x321c164, 0x321c661),
        (0x53d15d0, 'warm_ocean', 0x42f0548, 0x321c1d5, 0x321c1f5, 0x321c678),
        (0x53d15c0, 'lukewarm_ocean', 0x42f05a0, 0x321c320, 0x321c340, 0x321c6a2),
        (0x53d15c8, 'deep_lukewarm_ocean', 0x42f05b0, 0x321c3b0, 0x321c3d0, 0x321c6b7),
        (0x53d1428, 'cold_ocean', 0x42f0580, 0x321c447, 0x321c467, 0x321c6cc),
        (0x53d1430, 'deep_cold_ocean', 0x42f0590, 0x321c4d6, 0x321c4f6, 0x321c6e1),
        (0x53d1438, 'frozen_ocean', 0x42f05f0, 0x321c55f, 0x321c57f, 0x321c6f6),
        (0x53d1440, 'deep_frozen_ocean', 0x42f0600, 0x321c5ee, 0x321c60e, 0x321c70b),
    ]
    return registry_rows(pe, rows)


def registry_rows(pe, rows):
    result = {}
    for slot, name, string, create, save, store in rows:
        at = pe.offset(string)
        if pe.data[at:at+len(name)] != name.encode('ascii'):
            raise ValueError(f'Unexpected biome name at {string:#x}')
        call_at = pe.offset(create)
        if (pe.data[call_at] != 0xe8 or
            create+5+struct.unpack_from('<i', pe.data, call_at+1)[0] != 0x2fb0740):
            raise ValueError(f'Unexpected registration call at {create:#x}')
        store_at = pe.offset(store)
        code = pe.data[store_at:store_at+7]
        if (code[0] not in (0x48,0x4c) or code[1] != 0x89 or
            code[2]&0xc7 != 5 or store+7+struct.unpack_from('<i',code,3)[0] != slot):
            raise ValueError(f'Unexpected registry slot store at {store:#x}')
        result[hex(slot)] = dict(name=name, string_rva=hex(string),
                                create_call_rva=hex(create), save_rva=hex(save),
                                default_store_rva=hex(store))
    return result


def additional_registry(pe):
    # First registry initialization group, before any of these saved object
    # registers/stack slots are reused. Conditional stores are 0x321af41..afc3.
    return registry_rows(pe, [
        (0x53d1628, 'plains', 0x42ee354, 0x321a93e, 0x321a943, 0x321af41),
        (0x53d1508, 'desert', 0x42f03f8, 0x321a9f0, 0x321a9f5, 0x321af56),
        (0x53d1510, 'extreme_hills', 0x42f0400, 0x321aaaf, 0x321aab4, 0x321af6d),
        (0x53d1518, 'forest', 0x42f0434, 0x321ab64, 0x321ab69, 0x321af84),
        (0x53d14e8, 'taiga', 0x42f043c, 0x321ac18, 0x321ac1d, 0x321af99),
        (0x53d14f0, 'swampland', 0x42f0420, 0x321acc7, 0x321accc, 0x321afae),
        (0x53d14f8, 'river', 0x42f042c, 0x321ad79, 0x321ad7e, 0x321afc3),
        (0x53d1500, 'frozen_river', 0x42f0468, 0x321b0ea, 0x321b0ef, 0x321b5ed),
        (0x53d1540, 'ice_plains', 0x42f0478, 0x321b19a, 0x321b19f, 0x321b602),
        (0x53d1520, 'beach', 0x42f04c0, 0x321b3c6, 0x321b3e6, 0x321b65d),
        (0x53d1490, 'jungle', 0x42f0614, 0x321b703, 0x321b723, 0x321b833),
        (0x53d14a0, 'jungle_edge', 0x42f0678, 0x321b7f6, 0x321b816, 0x321b85d),
        (0x53d1478, 'stone_beach', 0x42f0688, 0x321b8b6, 0x321b8d6, 0x321b967),
        (0x53d1480, 'cold_beach', 0x42f0658, 0x321b92a, 0x321b94a, 0x321b97c),
        (0x53d14c8, 'birch_forest', 0x42f0668, 0x321b9b4, 0x321b9c6, 0x321baae),
        (0x53d14d8, 'roofed_forest', 0x42f06d8, 0x321ba71, 0x321ba91, 0x321bad8),
        (0x53d14e0, 'cold_taiga', 0x42f0698, 0x321bb24, 0x321bb44, 0x321bcc7),
        (0x53d14b0, 'mega_taiga', 0x42f0710, 0x321bc18, 0x321bc38, 0x321bcf1),
        (0x53d1420, 'extreme_hills_plus_trees', 0x42f06e8, 0x321bd50, 0x321bd70, 0x321bd8d),
        (0x53d13e8, 'savanna', 0x42f0708, 0x321bde9, 0x321be09, 0x321bebb),
        (0x53d13f0, 'savanna_plateau', 0x42f0538, 0x321be7a, 0x321be9a, 0x321bed0),
        # 'mesa' is an inline DWORD immediate in the native string builder.
        (0x53d13f8, 'mesa', 0x321befa, 0x321bf0f, 0x321bf2f, 0x321c03c),
        (0x53d1400, 'mesa_plateau_stone', 0x42f0510, 0x321bf85, 0x321bfa5, 0x321c051),
        (0x53d1468, 'bamboo_jungle', 0x42f05c8, 0x321c767, 0x321c787, 0x321c816),
        (0x53d15a0, 'sunflower_plains', 0x42f0828, 0x321c878, 0x321c87d, 0x321ca6b),
        (0x53d15b0, 'ice_plains_spikes', 0x42f07f8, 0x321c931, 0x321c946, 0x321ca95),
        (0x53d1600, 'savanna_mutated', 0x42f0880, 0x321c9b6, 0x321c9cb, 0x321cabf),
        (0x53d14c0, 'flower_forest', 0x42f08d0, 0x321cb59, 0x321cb7b, 0x321cb96),
        (0x53d1450, 'mesa_bryce', 0x42f0920, 0x321cc96, 0x321ccb8, 0x321ccd9),
        (0x53d1408, 'birch_forest_mutated', 0x42f0908, 0x321cd9e, 0x321cdb0, 0x321cdcd),
        (0x53d1410, 'redwood_taiga_mutated', 0x42f0798, 0x321ce2f, 0x321ce51, 0x321ce6e),
        (0x53d1418, 'extreme_hills_mutated', 0x42f0738, 0x321ce93, 0x321ceb5, 0x321ced2),
        (0x53d15f8, 'jagged_peaks', 0x432b778, 0x321d142, 0x321d154, 0x321d175),
        (0x53d1580, 'frozen_peaks', 0x432b7a0, 0x321d19a, 0x321d1ac, 0x321d1d0),
        (0x53d1588, 'snowy_slopes', 0x432b7b0, 0x321d1f5, 0x321d207, 0x321d22b),
        (0x53d1590, 'grove', 0x432b770, 0x321d250, 0x321d262, 0x321d286),
        (0x53d1598, 'meadow', 0x432b794, 0x321d2ab, 0x321d2bd, 0x321d2e1),
        (0x53d1560, 'stony_peaks', 0x432b898, 0x321d3bc, 0x321d3ce, 0x321d3f2),
        (0x53d1568, 'dripstone_caves', 0x432b760, 0x321d361, 0x321d373, 0x321d397),
        (0x53d1570, 'lush_caves', 0x432b788, 0x321d306, 0x321d318, 0x321d33c),
    ])


def initial_entries(pe):
    """Transcribe 0x346e5c0 with traced vanilla names and symbolic slots.

    Table slots come from stores in constructor 0x346dfb0: offsets 0x20..0x40
    and 0x48..0x68. The helper first emits a surface pair, then loops over five
    temperature ranges. Each iteration emits depth zero, depth one, then a
    second surface pair. These are actual ordered parameter ranges, with biome
    identity comes from native registration rather than Java tables.
    """
    full = interval(pe, 0x526ba20)
    depth_one = interval(pe, 0x440a9b0)
    entries = []
    registry = initial_registry(pe)

    def pair(temp, continent, slot):
        for depth in [[0, 0], depth_one]:
            entries.append({'biome_slot_rva': hex(slot),
                            'default_biome_name': registry[hex(slot)]['name'],
                            'ranges': [temp, full, continent, full,
                                       depth, full, [0, 0]]})

    pair(full, interval(pe, 0x526bb40), 0x53d1550)
    deep = [0x53d1440, 0x53d1430, 0x53d1460, 0x53d15c8, 0x53d15d0]
    shallow = [0x53d1438, 0x53d1428, 0x53d1458, 0x53d15c0, 0x53d15d0]
    for i in range(5):
        temp = interval(pe, 0x526ba30+16*i)
        pair(temp, interval(pe, 0x526bb50), deep[i])
        pair(temp, interval(pe, 0x526bb60), shallow[i])
    return entries


def middle_tables():
    # Constructor 0x346dfb0, object +0x70 and +0x138, temperature-major.
    return ([
        [0x53d1540, 0x53d1540, 0x53d1540, 0x53d14e0, 0x53d14e8],
        [0x53d1628, 0x53d1628, 0x53d1518, 0x53d14e8, 0x53d1410],
        [0x53d14c0, 0x53d1628, 0x53d1518, 0x53d14c8, 0x53d14d8],
        [0x53d13e8, 0x53d13e8, 0x53d1518, 0x53d1490, 0x53d1490],
        [0x53d1508]*5], [
        [0x53d15b0, 0, 0x53d14e0, 0, 0], [0, 0, 0, 0, 0x53d14b0],
        [0x53d15a0, 0, 0, 0x53d1408, 0],
        [0, 0, 0x53d1628, 0x53d14a0, 0x53d1468], [0]*5])


def valley_entries(pe):
    """Ordered 70-entry central valley pass 0x3470110, W=[-500,500].

    Native 0x3356ceb passes this interval. Its upper endpoint is nonnegative,
    selecting the optional middle-biome table where that table is non-null.
    Biome slots outside the initial registry still await name/ID tracing.
    """
    full = interval(pe, 0x526ba20)
    weird = interval(pe, 0x440a920)
    if weird != [-500, 500]:
        raise ValueError('Unexpected central valley interval')
    cold = interval(pe, 0x526ba30)
    remaining = [interval(pe, 0x526ba40)[0], interval(pe, 0x526ba70)[1]]
    early = [interval(pe, 0x526bad0)[0], interval(pe, 0x526bae0)[1]]
    middle = [interval(pe, 0x526baf0)[0], interval(pe, 0x526bb20)[1]]
    coast = interval(pe, 0x526bb70)
    near = interval(pe, 0x526bb90)
    coast_inland = [coast[0], interval(pe, 0x526bbb0)[1]]
    inland = [interval(pe, 0x526bb80)[0], interval(pe, 0x526bbb0)[1]]
    high = interval(pe, 0x526bb30)
    entries = []

    def pair(temp, humidity, continent, erosion, slot):
        for depth in [[0, 0], interval(pe, 0x440a9b0)]:
            entries.append({'biome_slot_rva': hex(slot),
                            'ranges': [temp, humidity, continent, erosion,
                                       depth, weird, [0, 0]]})

    # Calls 0x3470188 through 0x3470427, in native emission order.
    for temp, continent, erosion, slot in [
        (cold, coast, early, 0x53d1500), (remaining, coast, early, 0x53d14f8),
        (cold, near, early, 0x53d1500), (remaining, near, early, 0x53d14f8),
        (cold, coast_inland, middle, 0x53d1500),
        (remaining, coast_inland, middle, 0x53d14f8),
        (cold, coast, high, 0x53d1500), (remaining, coast, high, 0x53d14f8),
        (remaining, inland, high, 0x53d14f0), (cold, inland, high, 0x53d1500)]:
        pair(temp, full, continent, erosion, slot)

    # Constructor 0x346dfb0: tables at object +0x70 and +0x138.
    base, optional = middle_tables()
    far = [interval(pe, 0x526bba0)[0], interval(pe, 0x526bbb0)[1]]
    for t in range(5):
        for h in range(5):
            slot = optional[t][h] or base[t][h]
            if t == 4:
                slot = 0x53d13f8 if h < 3 else 0x53d1400
            pair(interval(pe, 0x526ba30+16*t),
                 interval(pe, 0x526ba80+16*h), far, early, slot)
    return entries


def terrain_tables():
    # Constructor object +0x200, +0x2c8 and +0x390.
    plateau = [
        [0x53d1540]*3+[0x53d14e0]*2,
        [0x53d1598, 0x53d1598, 0x53d1518, 0x53d14e8, 0x53d1410],
        [0x53d1598]*4+[0x53d14d8],
        [0x53d13f0, 0x53d13f0, 0x53d1518, 0x53d1518, 0x53d1490],
        [0x53d13f8]*3+[0x53d1400]*2]
    plateau_optional = [
        [0x53d15b0, 0, 0, 0, 0], [0, 0, 0x53d1598, 0x53d1598, 0x53d14b0],
        [0, 0, 0x53d1518, 0x53d14c8, 0], [0]*5,
        [0x53d1450, 0x53d1450, 0, 0, 0]]
    shattered = [
        [0x53d1418, 0x53d1418, 0x53d1510, 0x53d1420, 0x53d1420],
        [0x53d1418, 0x53d1418, 0x53d1510, 0x53d1420, 0x53d1420],
        [0x53d1510]*3+[0x53d1420]*2, [0]*5, [0]*5]
    return plateau, plateau_optional, shattered


def peak_entries(pe, weird_rva, high_slice=False, middle_slice=False):
    """Native peak/high helpers: eleven/thirteen pairs per T/H combination."""
    allowed = ((0x440d280, 0x440d2a0, 0x440a950, 0x440a980) if high_slice
               else (0x440d290, 0x440a960))
    if middle_slice:
        allowed = (0x440d270, 0x440d2b0, 0x440a940, 0x440a9a0)
    if weird_rva not in allowed:
        raise ValueError('Not a native peak/high pass')
    weird = interval(pe, weird_rva)
    positive = weird[1] >= 0
    base, optional = middle_tables()
    plateau, plateau_optional, shattered = terrain_tables()
    erosion = [interval(pe, 0x526bad0+16*i) for i in range(7)]
    coast_near = [interval(pe, 0x526bb70)[0], interval(pe, 0x526bb90)[1]]
    coast_all = [coast_near[0], interval(pe, 0x526bbb0)[1]]
    far_all = [interval(pe, 0x526bba0)[0], coast_all[1]]
    entries = []
    def pair(temp, humidity, continent, erode, slot):
        for depth in [[0, 0], interval(pe, 0x440a9b0)]:
            entries.append({'biome_slot_rva': hex(slot), 'ranges': [
                temp, humidity, continent, erode, depth, weird, [0, 0]]})

    if middle_slice:
        full = interval(pe, 0x526ba20)
        pair(full, full, interval(pe, 0x526bb70),
             [erosion[0][0], erosion[2][1]], 0x53d1478)
        remaining = [interval(pe, 0x526ba40)[0], interval(pe, 0x526ba70)[1]]
        pair(remaining, full, [interval(pe, 0x526bb90)[0], coast_all[1]],
             erosion[6], 0x53d14f0)
    for t in range(5):
        for h in range(5):
            selected = (optional[t][h] if positive else 0) or base[t][h]
            badlands = (0x53d1450 if not positive and h<2 else
                        0x53d13f8 if h<3 else 0x53d1400)
            middle = badlands if t==4 else selected
            slope = (badlands if t==4 else
                     (0x53d1588 if h<=1 else 0x53d1590) if t==0 else selected)
            high = ((plateau_optional[t][h] if positive else 0)
                    or plateau[t][h])
            broken = shattered[t][h] or selected
            windswept = 0x53d1600 if t>1 and h<4 and positive else broken
            peak = ((0x53d1580 if positive else 0x53d15f8) if t<=2 else
                    0x53d1560 if t==3 else badlands)
            # Calls 0x346f839..0x346fafe: retain overlaps and exact order.
            emissions = [
                (coast_all, erosion[0], peak),
                (coast_near, erosion[1], slope),
                (far_all, erosion[1], peak),
                (coast_near, [erosion[2][0], erosion[3][1]], selected),
                (far_all, erosion[2], high),
                (interval(pe, 0x526bba0), erosion[3], middle),
                (interval(pe, 0x526bbb0), erosion[3], high),
                (coast_all, erosion[4], selected),
                (coast_near, erosion[5], windswept),
                (far_all, erosion[5], broken),
                (coast_all, erosion[6], selected)]
            if high_slice:
                # 0x346f030, calls 0x346f285..0x346f5c6. Its near peak
                # selects cold slopes for all three coldest temperature rows.
                near_peak = (0x53d1588 if h<=1 else 0x53d1590) if t<=2 else high
                wind_selected = 0x53d1600 if t>1 and h<4 and positive else selected
                emissions = [
                    (interval(pe, 0x526bb70), [erosion[0][0], erosion[1][1]], selected),
                    (interval(pe, 0x526bb90), erosion[0], near_peak),
                    (far_all, erosion[0], peak),
                    (interval(pe, 0x526bb90), erosion[1], slope),
                    (far_all, erosion[1], near_peak),
                    (coast_near, [erosion[2][0], erosion[3][1]], selected),
                    (far_all, erosion[2], high),
                    (interval(pe, 0x526bba0), erosion[3], middle),
                    (interval(pe, 0x526bbb0), erosion[3], high),
                    (coast_all, erosion[4], selected),
                    (coast_near, erosion[5], wind_selected),
                    (far_all, erosion[5], broken),
                    (coast_all, erosion[6], selected)]
            if middle_slice:
                # 0x346e8f0. Negative W splits erosion[4] at the coast;
                # the coldest row alone receives an additional final pair.
                near_peak = (0x53d1588 if h<=1 else 0x53d1590) if t<=2 else high
                beach = 0x53d1480 if t==0 else 0x53d1508 if t==4 else 0x53d1520
                override = t>1 and h<4 and positive
                wind_middle = 0x53d1600 if override else selected
                wind_beach = (0x53d1600 if override else
                              selected if positive else beach)
                near = interval(pe, 0x526bb90)
                inland = [near[0], coast_all[1]]
                emissions = [
                    (inland, erosion[0], near_peak),
                    ([near[0], interval(pe, 0x526bba0)[1]], erosion[1], slope),
                    (interval(pe, 0x526bbb0), erosion[1], near_peak if t==0 else high),
                    (near, erosion[2], selected),
                    (interval(pe, 0x526bba0), erosion[2], middle),
                    (interval(pe, 0x526bbb0), erosion[2], high),
                    (coast_near, erosion[3], selected),
                    (far_all, erosion[3], middle)]
                if positive:
                    emissions.append((coast_all, erosion[4], selected))
                else:
                    emissions.extend([(interval(pe, 0x526bb70), erosion[4], beach),
                                      (inland, erosion[4], selected)])
                emissions.extend([
                    (interval(pe, 0x526bb70), erosion[5], wind_beach),
                    (near, erosion[5], wind_middle),
                    (far_all, erosion[5], broken),
                    (interval(pe, 0x526bb70), erosion[6], selected if positive else beach)])
                if t==0:
                    emissions.append((inland, erosion[6], selected))
            for continent, erode, slot in emissions:
                pair(interval(pe, 0x526ba30+16*t),
                     interval(pe, 0x526ba80+16*h), continent, erode, slot)
    return entries


def low_entries(pe, weird_rva):
    """Native low-slice helper 0x346fb60, including its cold-only tail."""
    if weird_rva not in (0x440d2d0, 0x440a930):
        raise ValueError('Not a native low pass')
    weird = interval(pe, weird_rva)
    positive = weird[1] >= 0
    full = interval(pe, 0x526ba20)
    base, optional = middle_tables()
    er = [interval(pe, 0x526bad0+16*i) for i in range(7)]
    coast = interval(pe, 0x526bb70)
    near = interval(pe, 0x526bb90)
    far = [interval(pe, 0x526bba0)[0], interval(pe, 0x526bbb0)[1]]
    inland = [near[0], far[1]]
    early = [er[0][0], er[1][1]]
    central = [er[2][0], er[3][1]]
    entries = []

    def pair(temp, humidity, continent, erosion, slot):
        for depth in [[0, 0], interval(pe, 0x440a9b0)]:
            entries.append({'biome_slot_rva': hex(slot), 'ranges': [
                temp, humidity, continent, erosion, depth, weird, [0, 0]]})

    # Two fixed pairs before the nested loop: 0x346fbd8 and 0x346fc2a.
    pair(full, full, coast, [er[0][0], er[2][1]], 0x53d1478)
    remaining = [interval(pe, 0x526ba40)[0], interval(pe, 0x526ba70)[1]]
    pair(remaining, full, inland, er[6], 0x53d14f0)
    for t in range(5):
        for h in range(5):
            selected = (optional[t][h] if positive else 0) or base[t][h]
            badlands = (0x53d1450 if not positive and h<2 else
                        0x53d13f8 if h<3 else 0x53d1400)
            middle = badlands if t==4 else selected
            slope = (badlands if t==4 else
                     (0x53d1588 if h<=1 else 0x53d1590) if t==0 else selected)
            beach = 0x53d1480 if t==0 else 0x53d1508 if t==4 else 0x53d1520
            override = t>1 and h<4 and positive
            wind_middle = 0x53d1600 if override else selected
            wind_beach = (0x53d1600 if override else
                          selected if positive else beach)
            emissions = [
                (near, early, middle), (far, early, slope),
                (near, central, selected), (far, central, middle),
                (coast, [er[3][0], er[4][1]], beach),
                (inland, er[4], selected), (coast, er[5], wind_beach),
                (near, er[5], wind_middle), (far, er[5], selected),
                (coast, er[6], beach)]
            if t==0:
                emissions.append((inland, er[6], selected))
            for continent, erosion, slot in emissions:
                pair(interval(pe, 0x526ba30+16*t),
                     interval(pe, 0x526ba80+16*h), continent, erosion, slot)
    return entries


def cave_entries(pe):
    """Two unconditional cave entries after all thirteen surface passes.

    Factory calls 0x3356dfd and 0x3356e21 feed helper 0x34708a0. Unlike the
    surface-pair helper, this helper appends exactly one entry per invocation.
    A later experimental deep_dark call is conditional and excluded here.
    """
    full = interval(pe, 0x526ba20)
    depth = interval(pe, 0x440a970)
    rows = [
        ('dripstone_caves', 0x432b760, 0x53d1568,
         full, interval(pe, 0x526bbc0)),
        ('lush_caves', 0x432b788, 0x53d1570,
         interval(pe, 0x526bbd0), full)]
    result = []
    for name, string, slot, humidity, continent in rows:
        at = pe.offset(string)
        if pe.data[at:at+len(name)] != name.encode('ascii'):
            raise ValueError(f'Unexpected cave biome name at {string:#x}')
        result.append({'biome_slot_rva': hex(slot), 'default_biome_name': name,
                       'ranges': [full, humidity, continent, full,
                                  depth, full, [0, 0]]})
    return result


def factory_entries(pe):
    """Complete transcribed default order, excluding experimental deep dark."""
    result = initial_entries(pe)
    for rva, kind in [
        (0x440d270, 'middle'), (0x440d280, 'high'), (0x440d290, 'peak'),
        (0x440d2a0, 'high'), (0x440d2b0, 'middle'), (0x440d2d0, 'low'),
        (0x440a920, 'valley'), (0x440a930, 'low'), (0x440a940, 'middle'),
        (0x440a950, 'high'), (0x440a960, 'peak'), (0x440a980, 'high'),
        (0x440a9a0, 'middle')]:
        if kind=='valley':
            entries = valley_entries(pe)
        elif kind=='low':
            entries = low_entries(pe, rva)
        else:
            entries = peak_entries(pe, rva, high_slice=kind=='high',
                                   middle_slice=kind=='middle')
        result.extend(entries)
    result.extend(cave_entries(pe))
    registry = initial_registry(pe) | additional_registry(pe)
    for entry in result:
        if entry['biome_slot_rva'] in registry:
            entry['default_biome_name'] = registry[entry['biome_slot_rva']]['name']
            entry['public_biome_symbol'] = public_biome_symbol(entry['default_biome_name'])
    return result


def public_biome_symbol(native_name):
    """Map native names to this project's BiomeID symbols, not runtime IDs."""
    aliases = {
        'extreme_hills': 'mountains', 'swampland': 'swamp',
        'ice_plains': 'snowy_tundra', 'mushroom_island': 'mushroom_fields',
        'stone_beach': 'stone_shore', 'cold_beach': 'snowy_beach',
        'roofed_forest': 'dark_forest', 'cold_taiga': 'snowy_taiga',
        'mega_taiga': 'giant_tree_taiga',
        'extreme_hills_plus_trees': 'wooded_mountains',
        'mesa': 'badlands', 'mesa_plateau_stone': 'wooded_badlands_plateau',
        'mesa_bryce': 'eroded_badlands',
        'birch_forest_mutated': 'tall_birch_forest',
        'redwood_taiga_mutated': 'giant_spruce_taiga',
        'extreme_hills_mutated': 'gravelly_mountains',
        'ice_plains_spikes': 'ice_spikes', 'savanna_mutated': 'shattered_savanna',
    }
    return aliases.get(native_name, native_name)


def inspect(pe):
    # These are contiguous seven-dimensional parameter-range constants, not
    # float values to multiply by 10000 again. Preserve truncation artifacts.
    groups = [('full', 0x526ba20, 1), ('temperature', 0x526ba30, 5),
              ('humidity', 0x526ba80, 5), ('erosion', 0x526bad0, 7),
              ('continentalness', 0x526bb40, 5),
              ('additional_ranges', 0x526bb90, 5)]
    passes = [(0x440d270, 0x346e8f0), (0x440d280, 0x346f030),
              (0x440d290, 0x346f620), (0x440d2a0, 0x346f030),
              (0x440d2b0, 0x346e8f0), (0x440d2d0, 0x346fb60),
              (0x440a920, 0x3470110), (0x440a930, 0x346fb60),
              (0x440a940, 0x346e8f0), (0x440a950, 0x346f030),
              (0x440a960, 0x346f620), (0x440a980, 0x346f030),
              (0x440a9a0, 0x346e8f0)]
    return {
        'client_sha256': EXPECTED_SHA256,
        'factory_rva': '0x3356b20',
        'constructor_rva': '0x346dfb0',
        'initial_pass_rva': '0x346e5c0',
        'intervals': {name: [interval(pe, start+16*i) for i in range(count)]
                      for name, start, count in groups},
        'ordered_weirdness_passes': [
            {'range_rva': hex(rva), 'range': interval(pe, rva),
             'helper_rva': hex(helper)} for rva, helper in passes],
        'surface_depths': [[0, 0], interval(pe, 0x440a9b0)],
        'entry_stride': 0xe0,
        'append_helper_rva': '0x34707f0',
        'surface_pair_helper_rva': '0x3470540',
        'initial_ordered_entries': initial_entries(pe),
        'initial_default_registry': initial_registry(pe),
        'additional_default_registry': additional_registry(pe),
        'central_valley_ordered_entries': valley_entries(pe),
        'peak_ordered_entries': [peak_entries(pe, rva) for rva in (0x440d290, 0x440a960)],
        'low_ordered_entries': [low_entries(pe, rva) for rva in (0x440d2d0, 0x440a930)],
        'high_ordered_entries': [peak_entries(pe, rva, True) for rva in
                                (0x440d280, 0x440d2a0, 0x440a950, 0x440a980)],
        'middle_ordered_entries': [peak_entries(pe, rva, middle_slice=True) for rva in
                                  (0x440d270, 0x440d2b0, 0x440a940, 0x440a9a0)],
        'final_cave_ordered_entries': cave_entries(pe),
        'factory_ordered_entries': factory_entries(pe),
        'limits': 'Manual native transcription; remaining biome identities/IDs and independent parity validation unfinished.'
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    args = parser.parse_args()
    print(json.dumps(inspect(NativePE(args.exe)), indent=2))


if __name__ == '__main__':
    main()
