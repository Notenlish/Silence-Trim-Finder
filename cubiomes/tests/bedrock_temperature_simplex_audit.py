"""Read-only pinned-PE audit of temperature simplex constants and gradients.

The gradient vector is initialized at runtime by 6fac30 -> 2c5d460.
Reconstruct its nine ordered SIMD source loads without executing client code.
This checks data provenance, not sampler implementation or game parity.
"""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe = NativePE(path)
    expected = {
        0x440914c: 0x3f800000, 0x4408ee0: 0x3f000000,
        0x4409ac8: 0x428c0000, 0x42b9854: 0x3e58658c,
        0x44095e8: 0x40000000, 0x42b9364: 0x3ebb67ae,
    }
    for rva, bits in expected.items():
        actual = struct.unpack_from('<I', pe.data, pe.offset(rva))[0]
        if actual != bits:
            raise ValueError(f'Constant mismatch at {rva:#x}')
    # Stack destinations in 6fac30 are contiguous from entry RSP-0x98
    # to entry RSP-0x08; the latter is the exclusive end passed in r8.
    sources = [0x440cf90, 0x440cfb0, 0x440ac80, 0x440cfb0,
               0x440ac20, 0x440cfa0, 0x440ac20, 0x440c1d0, 0x440cfc0]
    data = b''.join(pe.data[pe.offset(r):pe.offset(r)+16] for r in sources)
    gradients = [struct.unpack_from('<fff', data, i*12) for i in range(12)]
    wanted = [(1,1,0),(-1,1,0),(1,-1,0),(-1,-1,0),
              (1,0,1),(-1,0,1),(1,0,-1),(-1,0,-1),
              (0,1,1),(0,-1,1),(0,1,-1),(0,-1,-1)]
    if gradients != wanted:
        raise ValueError('Gradient initializer data mismatch')
    print('Verified 6 float constants and 12 gradient triplets; no client code executed.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    audit(parser.parse_args().exe)
