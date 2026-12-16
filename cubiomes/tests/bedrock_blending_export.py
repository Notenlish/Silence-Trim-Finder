"""Float32 transcription of native valid-entry blend 0x350a9e0.

Synthetic explicit inputs only; no game execution or world-cache evidence.
"""
import itertools
import struct
import numpy as np

F=np.float32


def blend(parameters,weight,height):
    w=F(weight*F(1/28))
    w=F(min(1,max(0,w)))
    cube=F(F(F(w+w)*w)*w)
    smooth=F(F(F(w*F(3))*w)-cube)
    h=F(((int(height)+32768)%65536)-32768)
    h=F(h+F(.5))
    phase=F(np.fmod(F(F(np.fmod(h,F(8)))+F(8)),F(8)))
    triple=F(phase*F(3))
    numerator=F(F(F(h-F(128))*F(32))-F(F(F(h-F(120))*F(3))*phase))
    numerator=F(numerator+F(triple*phase))
    old=F(numerator*F(F(1/128)/F(F(32)-triple)))
    return [F(F(F(parameters[0]-old)*smooth)+old),
            F(F(F(parameters[1]-F(1280))*smooth)+F(1280)),F(smooth*parameters[2])]


def bits(x):
    return f'UINT32_C(0x{struct.unpack("<I",struct.pack("<f",x))[0]:08x})'


if __name__=='__main__':
    print('/* Independent NumPy/native blend transcription; synthetic inputs. */')
    print('static const BlendFixture blendFixtures[] = {')
    weights=[F(-1),F(0),F(.0001),F(7),F(14),np.nextafter(F(28),F(0)),F(28),F(29)]
    heights=[F(v) for v in [-65536.5,-32769,-32768,-128.75,-.5,0,63.75,32767,32768,65535.5,2147483520]]
    parameters=[[F(v) for v in row] for row in [(0,1280,0),(-.50375,512,.75),(1.25,-1,-.125)]]
    for p,w,h in itertools.product(parameters,weights,heights):
        print('{{'+','.join(map(bits,p))+'},'+bits(w)+','+bits(h)+',{'
              +','.join(map(bits,blend(p,w,h)))+'}},')
    print('};')
    print('static const DensityBlendFixture densityBlendFixtures[] = {')
    for density,distance,cached in itertools.product(
            map(F,[-1024,-.125,0,1.234567,4096]),
            [F(-1),F(0),F(.25),F(1.5),np.nextafter(F(3),F(0)),F(3),F(4)],
            map(F,[-.5,0,.1234567,64])):
        w=F(min(1,max(0,F(distance*F(1/3)))))
        c=F(cached*F(64))
        out=F(F(F(density-c)*w)+c)
        print('{'+','.join(map(bits,[density,distance,cached,out]))+'},')
    print('};')
