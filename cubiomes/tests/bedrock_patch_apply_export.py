"""Independent seeded legacy-patch composition, explicit synthetic provider.

No C or client execution. Includes the absent-patch outer-rounding branch.
"""
import itertools
import numpy as np
from bedrock_blending_export import bits
from bedrock_blending_noise_export import initialize, sample as simplex
from bedrock_terrain_patch_export import sample as interpolate
from bedrock_patch_convert_export import convert
F=np.float32
CORNERS=list(map(F,[.25,-.2,1,.45,3,.1,5,1.5]))


if __name__=='__main__':
    print('/* Independent seeded legacy patch composition, synthetic provider. */')
    print('static const PatchApplyFixture patchApplyFixtures[] = {')
    seeds=[0,1,42,4294967297,0xffffffffffffffff,0x8000000000000000]
    points=[(0,0),(1,3),(-1,-1),(-7500000,7500000),(7500000,-7500000),(-123456,789012)]
    for seed in seeds:
        noise=initialize(seed)
        for (x,z),p,has in itertools.product(points,[(-.50375,512,.75),(1e-9,1280,-.125)],[0,1]):
            p=list(map(F,p))
            shifted=[F(p[0]+F(.518750011920929)),*p[1:]]
            ox,oz=(x//4)*4,(z//4)*4
            lx,lz=x-ox,z-oz
            out=shifted
            if has:
                sx,sz=F(F(F(x+lx)*F(3))+F(1.5)),F(F(F(z+lz)*F(3))+F(1.5))
                perturbation=F(F(simplex(noise,sx,sz)*F(1/255))*F(.15))
                h,w=interpolate(CORNERS,lx,lz,perturbation)
                out=convert(shifted,h,w,-64)
            out=[F(out[0]+F(-.518750011920929)),*out[1:]]
            print(f'{{UINT64_C({seed}),{x},{z},{ox},{oz},{has},'+'{'+','.join(map(bits,p))+'},{'
                  +','.join(map(bits,out))+'}},')
    print('};')
