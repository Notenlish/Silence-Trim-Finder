"""Independent native float-simplex transcription (0x30504a0).

Seed schedule from 0x33578d0/0x3050390/0x2c55210. No client/C execution.
"""
import numpy as np
from bedrock_climate_export import mix, named, Stream, MASK
from bedrock_blending_export import bits

F = np.float32
GRAD = [(1,1),(-1,1),(1,-1),(-1,-1),(1,0),(-1,0),
        (1,0),(-1,0),(0,1),(0,-1),(0,1),(0,-1)]


def initialize(seed):
    a = seed ^ 0x6a09e667f3bcc909
    root = Stream(mix(a), mix((a+0x9e3779b97f4a7c15)&MASK))
    rng = named((root.word(),root.word()), 'minecraft:blending')
    result = []
    for _ in range(8):
        for d in range(3):
            rng.word()
        p = list(range(256))
        for i in range(256):
            j = i+rng.bounded(256-i)
            p[i],p[j] = p[j],p[i]
        result.append(p)
    return result


def corner(g,x,z):
    t = F(F(F(.5)-F(x*x))-F(z*z))
    if t < 0:
        return F(0)
    dot = F(F(z*F(GRAD[g][1]))+F(x*F(GRAD[g][0])))
    return F(F(dot*t)*F(F(t*t)*t))


def sample(state,x,z):
    frequency,total = F(1),F(0)
    G,S = F(.21132487058639526),F(.3660253882408142)
    for p in state:
        px,pz = F(frequency*x),F(frequency*z)
        skew = F(F(pz+px)*S)
        sx,sz = F(skew+px),F(skew+pz)
        i,j = int(sx)-int(sx<=0),int(sz)-int(sz<=0)
        unskew = F(F(i+j)*G)
        dx,dz = F(px-F(F(i)-unskew)),F(pz-F(F(j)-unskew))
        ix,iz = int(dx>dz),int(dx<=dz)
        mx,mz = F(F(dx-F(ix))+G),F(F(dz-F(iz))+G)
        tx,tz = F(F(F(G*F(2))+dx)-F(1)),F(F(F(G*F(2))+dz)-F(1))
        a,b = i&255,j&255
        indices = [p[(a+p[b])&255]%12,
                   p[(a+ix+p[(b+iz)&255])&255]%12,
                   p[(a+1+p[(b+1)&255])&255]%12]
        first,middle,last = [F(corner(g,u,v)*F(70)) for g,u,v in
                             zip(indices,[dx,mx,tx],[dz,mz,tz])]
        total = F(total+F(F(F(middle+first)+last)/frequency))
        frequency = F(frequency*F(.5))
    return total


if __name__ == '__main__':
    seeds = [0,1,42,4294967297,0xffffffffffffffff,0x8000000000000000]
    points = [(0,0),(-0.,0.),(1.5,-2.5),(-1,1),(.000001,-.000001),
              (12345.625,-998.125),(30000000,-30000000),(-30000000,30000000),
              (1,1),(-128,-128),(-.5,-.5),(22.5,22.5)]
    print('/* Independent native float-simplex seeded vectors. */')
    print('static const BlendingStateFixture blendingStateFixtures[] = {')
    for seed in seeds:
        h = 14695981039346656037
        for p in initialize(seed):
            for v in p:
                h = ((h^v)*1099511628211)&MASK
        print(f'{{UINT64_C({seed}),UINT64_C({h})}},')
    print('};\nstatic const BlendingNoiseFixture blendingNoiseFixtures[] = {')
    for seed in seeds:
        state = initialize(seed)
        for x,z in points:
            x,z = F(x),F(z)
            print(f'{{UINT64_C({seed}),{bits(x)},{bits(z)},{bits(sample(state,x,z))}}},')
    print('};')
