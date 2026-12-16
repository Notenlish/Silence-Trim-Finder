"""Independent NumPy MT vectors for native-derived stronghold population stages.

No game/reference checkout is needed. Geometry and call counts are from the
native audit in docs/bedrock-strongholds.md, not additional game observations.
Prints a C fixture header to stdout.
"""
import numpy as np


def fnv(values):
    result = 14695981039346656037
    for value in values:
        result = ((result ^ int(value)) * 1099511628211) & ((1 << 64) - 1)
    return result


def main():
    # type IDs follow the public enum; this is an independent dense-shell and
    # vectorized post-shell calculation, not calls to the C implementation.
    cases = [
        (0, 0, 11, 0, 0), (1, 623, 11, 0, 0), (1846776050, 0, 11, 0, 0),
        (0, 0, 10, 0, 0), (1846776050, 772, 10, 0, 0),
        (42, 600, 10, 1, 3), (1, 0, 10, 0, 1), (42, 623, 10, 1, 2),
        (0, 0, 1, 3, 0), (14, 623, 1, 0, 0),
        (1, 17, 0, 0, 0), (0xffffffff, 0, 7, 0, 0),
        (42, 0, 3, 0, 0), (42, 623, 4, 0, 0),
        (1846776050, 2818, 9, 0, 1), (42, 0, 9, 0, 0),
        (42, 623, 12, 0, 0),
        (42, 623, 6, 0, 0), (1, 0, 5, 2, 1), (42, 600, 5, 2, 0),
        (1, 0, 5, 0, 0), (1, 0, 5, 1, 0), (1, 0, 5, 3, 0), (1, 0, 5, 4, 0),
        (42, 623, 2, 0, 0), (0xffffffff, 0, 2, 0, 0),
        (42, 623, 8, 0, 0), (0xffffffff, 0, 8, 15, 0),
    ]
    sizes = {0: (5, 11, 5), 1: (5, 5, 7), 3: (5, 5, 5), 4: (5, 5, 5),
             2: (9, 5, 11), 5: (11, 7, 11), 6: (5, 11, 8), 8: (10, 9, 11),
             7: (5, 11, 5), 9: (5, 5, 7), 10: (14, 6, 15),
             11: (11, 8, 16), 12: (5, 5, 3)}
    print('/* NumPy MT fixtures; native phase audit: docs/bedrock-strongholds.md. */')
    print('/* Not additional game observations. */')
    print('static const PopulationFixture populationFixtures[] = {')
    for seed, skip, kind, variant, chest_mask in cases:
        sx, sy, sz = sizes[kind]
        if kind == 10 and variant:
            sy = 11
        raw = np.random.RandomState(seed).randint(0, 2**32, size=skip+4000, dtype=np.uint32)
        floats = (raw.astype(np.float64) / 2**32).astype(np.float32)
        cursor = skip
        boundary = np.zeros((sy, sx, sz), dtype=bool)
        boundary[[0, -1], :, :] = True
        boundary[:, [0, -1], :] = True
        boundary[:, :, [0, -1]] = True
        shell = np.zeros((sy, sx, sz), dtype=np.uint8)
        count = int(boundary.sum()) if kind != 12 else 0
        values = floats[cursor:cursor+count]
        if count:
            shell[boundary] = np.select([values < np.float32(.2), values < np.float32(.5),
                                        values < np.float32(.55)], [2, 3, 4], default=1)
        cursor += count
        details = []
        if kind in (2, 8, 11):
            detail_count = {2: 12, 8: 109, 11: 108}[kind]
            values = floats[cursor:cursor+detail_count]
            details = np.select([values < np.float32(.2), values < np.float32(.5),
                                 values < np.float32(.55)], [2, 3, 4], default=1)
            cursor += detail_count
        eyes = torches = 0
        webs = [0] * 9
        if kind == 11:
            eyes = sum(1 << i for i, f in enumerate(floats[cursor:cursor+12]) if f > np.float32(.9))
            cursor += 12
        if kind == 1:
            torches = sum(1 << i for i, f in enumerate(floats[cursor:cursor+4]) if f < np.float32(.1))
            cursor += 4
        if kind == 10:
            for i, value in enumerate(floats[cursor:cursor+520]):
                if value <= np.float32(.07):
                    webs[i // 64] |= 1 << (i % 64)
            cursor += 520
        loot = [0, 0]
        for i in range(2):
            if chest_mask & (1 << i):
                loot[i] = int(raw[cursor]) >> 1
                cursor += 1
        masks = ','.join(f'UINT64_C(0x{mask:x})' for mask in webs)
        print(f'    {{{seed}U,{skip},{kind},{variant},{chest_mask},'
              f'{{{sx},{sy},{sz}}},{cursor-skip},{count},'
              f'UINT64_C(0x{fnv(shell.flat):x}),UINT64_C(0x{fnv(details):x}),'
              f'{{{masks}}},{eyes},{torches},{{{loot[0]}U,{loot[1]}U}},{int(raw[cursor])}U}},')
    print('};')


if __name__ == '__main__':
    main()
