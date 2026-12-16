"""Independent native-transcribed seeded climate construction.

MD5 via hashlib; integer stream math from the standalone Perlin transcription;
NumPy float32 operations reproduce audited constructor rounding. No game data
or repository C implementation is executed.
"""
import hashlib
import numpy as np
from bedrock_perlin_init_export import Stream, MASK
from bedrock_spline_export import F, bits
from bedrock_noise_export import perlin_state

CONFIG = [
    ('temperature',-10,[1.5,0,1,0,0,0]),
    ('vegetation',-8,[1,1,0,0,0,0]),
    ('continentalness',-9,[1,1,2,2,2,1,1,1,1]),
    ('erosion',-9,[1,1,0,1,1]),
    ('offset',-3,[1,1,1,0]),
    ('ridge',-7,[1,2,1,0,0,0]),
]


def mix(x):
    x=((x^(x>>30))*0xbf58476d1ce4e5b9)&MASK
    x=((x^(x>>27))*0x94d049bb133111eb)&MASK
    return x^(x>>31)


def named(pair,name):
    digest=hashlib.md5(name.encode('ascii')).digest()
    a=pair[0]^int.from_bytes(digest[:8],'big')
    b=pair[1]^int.from_bytes(digest[8:],'big')
    if not a|b:
        a,b=0x9e3779b97f4a7c15,0x6a09e667f3bcc909
    return Stream(a,b)


def climate(seed):
    a=seed^0x6a09e667f3bcc909
    root=Stream(mix(a),mix((a+0x9e3779b97f4a7c15)&MASK))
    pair=root.word(),root.word()
    for name,first,amps in CONFIG:
        stream=named(pair,'minecraft:'+name)
        octaves=[]
        for _ in range(2):
            factory=stream.word(),stream.word()
            for i,amp in enumerate(amps):
                if not amp:
                    continue
                rng=named(factory,f'octave_{first+i}')
                offsets=[F((rng.word()>>11)*2.0**-45) for _ in range(3)]
                permutation=list(range(256))
                for j in range(256):
                    k=j+rng.bounded(256-j)
                    permutation[j],permutation[k]=permutation[k],permutation[j]
                weight=F(F(F(2**(len(amps)-1-i))/F(2**len(amps)-1))*F(amp))
                frequency=F(2.0**(first+i))
                octaves.append((offsets,weight,frequency,permutation))
        active=[i for i,a in enumerate(amps) if a]
        denominator=F(F(.1)*F(F(1)+F(F(1)/F(active[-1]-active[0]+1))))
        normalization=F((1/6)/float(denominator))
        yield normalization,octaves


def sample(state, xyz):
    scale,octaves=state
    xyz=np.asarray(xyz,dtype=np.float32)
    count=len(octaves)//2
    sums=[]
    for half in range(2):
        coords=F(xyz*F(337/331)) if half else xyz
        result=F(0)
        for offsets,amp,freq,perm in octaves[half*count:(half+1)*count]:
            result=F(result+F(perlin_state(perm,offsets,F(coords*freq))*amp))
        sums.append(result)
    return F(F(sums[0]+sums[1])*scale)


if __name__ == '__main__':
    print('/* Independent native-transcribed climate construction; no game observations. */')
    print('static const ClimateFixture climateFixtures[] = {')
    for seed in [0,1,42,4294967297,0xffffffffffffffff,0x8000000000000000]:
        for kind,(scale,octaves) in enumerate(climate(seed)):
            print(f'{{UINT64_C(0x{seed:016x}),{kind},{len(octaves)//2},0x{bits(scale):08x}U,{{')
            for offsets,weight,frequency,permutation in octaves:
                raw=','.join(f'0x{bits(x):08x}U' for x in [*offsets,weight,frequency])
                perm=','.join(map(str,permutation))
                print(f'{{{{{raw}}},{{{perm}}}}},')
            print('}},')
    print('};')
    print('static const ClimateSampleFixture climateSampleFixtures[] = {')
    for seed in [0,1,42,4294967297,0xffffffffffffffff,0x8000000000000000]:
        for kind,state in enumerate(climate(seed)):
            for point in [(0,0,0),(1.25,-2.5,3.75),(-12345.625,17.9,9999.125),(7500000,-64,-7500000)]:
                raw=','.join(f'0x{bits(x):08x}U' for x in point)
                print(f'{{UINT64_C(0x{seed:016x}),{kind},{{{raw}}},0x{bits(sample(state,point)):08x}U}},')
    print('};')
