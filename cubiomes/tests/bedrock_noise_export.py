"""Independent NumPy vectors for native float noise math, with synthetic noise state."""
import itertools
import math
import numpy as np

F = np.float32
GRADS = np.array([[1,1,0],[-1,1,0],[1,-1,0],[-1,-1,0],
                  [1,0,1],[-1,0,1],[1,0,-1],[-1,0,-1],
                  [0,1,1],[0,-1,1],[0,1,-1],[0,-1,-1],
                  [1,1,0],[0,-1,1],[-1,1,0],[0,-1,-1]], dtype=np.float32)


def bits(x):
    return int(np.asarray(x, dtype=np.float32).view(np.uint32))


def perlin(variant, xyz):
    p = (np.arange(256)*73 + variant*29) % 256
    offsets = np.array([variant*.125+.25, variant*1.5+17.125, variant*3.25+63.5], dtype=np.float32)
    return perlin_state(p,offsets,xyz)


def perlin_state(p, offsets, xyz):
    p = np.asarray(p,dtype=np.int64)
    offsets = np.asarray(offsets,dtype=np.float32)
    pos = np.asarray(xyz, dtype=np.float32) + offsets
    base = np.floor(pos)
    local = pos-base
    cell = base.astype(np.int64) % 256
    vals = np.empty((2,2,2),dtype=np.float32)  # Y,Z,X
    for iy, iz, ix in itertools.product(range(2),repeat=3):
        h = p[(cell[0]+ix)%256]
        h = p[(h+cell[1]+iy)%256]
        h = p[(h+cell[2]+iz)%256]
        v = GRADS[h%16] * (local-np.array([ix,iy,iz],dtype=np.float32))
        vals[iy,iz,ix] = F(F(v[1]+v[0])+v[2])
    # Vectorized fade and tensor reduction in native X,Y,Z order.
    t = F(F(F(F(local*F(6))-F(15))*local)+F(10))
    t = F(F(t*local)*F(local*local))
    vals = F(F(vals[:,:,1]-vals[:,:,0])*t[0])+vals[:,:,0]
    vals = F(F(vals[1,:]-vals[0,:])*t[1])+vals[0,:]
    return F(F(vals[1]-vals[0])*t[2])+vals[0]


def double(variant, xyz):
    xyz = np.asarray(xyz,dtype=np.float32)
    sums = []
    for b, count in ((0,3),(1,2)):
        pos = F(xyz*F(337/331)) if b else xyz
        total = F(0)
        for i in range(count):
            amp = F((i+1)/6) if not b else F(.25*(i+1))
            if not b and i == 2:
                amp = F(0)  # disabled octave
            frequency = F(math.ldexp(1,(-4 if b else -6)+i))
            if amp:
                total = F(total+F(perlin(variant+3*b+i,F(pos*frequency))*amp))
        sums.append(total)
    return F(F(sums[0]+sums[1])*F(10/6))


if __name__ == '__main__':
    points = [(0,0,0),(1.25,-2.5,3.75),(-.25,-17.125,-63.5),
              (-256.00003,255.99998,-.00001),(12345.625,-17.9,9999.125),
              (7500000,-64,-7500000),(16777216,0,-16777216)]
    print('/* NumPy float noise math; synthetic permutations/coefficients, not seed parity. */')
    print('static const NoiseFixture noiseFixtures[] = {')
    for mode, method in enumerate((perlin,double)):
        for variant in range(4):
            for xyz in points:
                coords = ','.join(f'0x{bits(v):08x}U' for v in xyz)
                print(f'{{{mode},{variant},{{{coords}}},0x{bits(method(variant,xyz)):08x}U}},')
    print('};')
