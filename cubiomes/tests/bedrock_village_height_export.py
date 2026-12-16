"""Independent NumPy float32 vectors for the native fallback village-height scan.

Explicit terrain pairs, not world-derived heights or game observations.
"""
import numpy as np


def scan(lo, hi, offset, factor):
    f = np.float32
    # Vectorized evaluation of all forty cells, in descending native order.
    cells = np.arange(39, -1, -1, dtype=np.int32)
    y = (cells + lo//8) * 8
    slope = f(f(f(1) - f(y * f(1/128))) + offset) * factor
    d = f(slope * np.where(slope > 0, f(4), f(1))) - f(90)
    top = f((hi//8 - lo//8 - cells - 8) * f(.5))
    d = np.where(top < 0, f(-10),
                 np.where(top <= 1, f(f(d + f(10)) * top) - f(10), d))
    bottom = f(cells * f(1/3))
    d = np.where(bottom <= 1, f(f(d-f(15)) * bottom) + f(15), d)
    hits = np.flatnonzero(d > f(50))
    raw = int(y[hits[0]]) & 65535 if len(hits) else 32767
    return raw if raw < 32768 else raw - 65536


def bits(v):
    return int(np.asarray(v, dtype=np.float32).view(np.uint32))


if __name__ == '__main__':
    f = np.float32
    cases = [(-.50375, 6.3), (-.51875, 4.69), (0, 6.25), (.5, 3.95),
             (1, 6.3), (10, 6.3), (100, .625), (-100, 1), (0, 0), (0, -1),
             (2, 100), (1, .001),
             # Native terrain-shaper constructor multiplies factor by 128.
             (-.50375, 128*6.3), (-.7, 128*3.95), (-.2, 128*6.25),
             (0, 128*5.47), (.3, 128*4.69), (1, 128*.625)]
    # Pairs at/adjacent to strict-50 transitions and the upper slide at index 39.
    for x in (5.35, 8.9375):
        v = f(x)
        for n in (np.nextafter(v, f(-np.inf)), v, np.nextafter(v, f(np.inf))):
            cases.append((n, 6.25))
    print('/* NumPy/native-scan vectors; explicit terrain pairs, no game observations. */')
    print('static const HeightFixture heightFixtures[] = {')
    for lo, hi in ((-64, 320), (0, 256), (-63, 319), (-32768, -32760), (32760, 32767)):
        for off, factor in cases:
            h = scan(lo, hi, f(off), f(factor))
            print(f'{{{lo},{hi},0x{bits(off):08x}U,0x{bits(factor):08x}U,{h}}},')
    print('};')
