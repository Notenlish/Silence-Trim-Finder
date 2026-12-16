"""Independent NumPy/integer transcription of 0x308e140 post-sample path."""
import itertools
import numpy as np
from bedrock_blending_export import bits
F=np.float32


def short(n):
    return (n+32768)%65536-32768


def convert(parameters,height,weight,bias):
    offset,factor,jaggedness=map(F,parameters)
    if offset<0:
        base=int(F(F(offset+F(1))*F(128)))&65535
    else:
        base=(128-int(F(offset*F(-126))))&65535
    h=int(F(F(F(height*F(4))*F(4.25))+F(63.75)))
    delta=short(bias+((base-h)&65535))
    correction=int(F(F(delta)*F(weight-F(1))))
    final=short(base+correction)
    scale=F(1/128 if final<128 else 1/126)
    return [F(F(F(final)-F(128))*scale),
            F(F(weight*factor)+F(F(F(1)-weight)*F(600))),jaggedness]


if __name__=='__main__':
    print('/* Independent native terrain patch conversion: synthetic inputs. */')
    print('static const PatchConvertFixture patchConvertFixtures[] = {')
    parameters=[(-.75,512,.3),(0,1280,-.0),(.001,600,1),(2.5,-1,-.125),(-300,0,.75)]
    heights=list(map(F,[-32768,-64,-.125,0,.55,319,32767]))
    weights=list(map(F,[0,.125,.5,1]))
    for p,h,w,b in itertools.product(parameters,heights,weights,[-32768,-64,0,32767]):
        p=list(map(F,p))
        print('{{'+','.join(map(bits,p))+'},{'+bits(h)+','+bits(w)+'},'+str(b)+',{'
              +','.join(map(bits,convert(p,h,w,b)))+'}},')
    print('};')
