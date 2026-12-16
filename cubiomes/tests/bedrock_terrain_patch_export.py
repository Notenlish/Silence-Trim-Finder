"""Independent float32 transcription of terrain patch RVA 0x308e020.

Synthetic inputs; does not execute repository C or client code.
"""
import itertools
import numpy as np
from bedrock_blending_export import bits

F = np.float32


def sample(c, x, z, perturbation):
    u, v = F(F(F(x)*F(.25))+F(.125)), F(F(F(z)*F(.25))+F(.125))
    a, b = F(F(1)-u), F(F(1)-v)
    high = F(F(a*c[2])+F(u*c[6]))
    low = F(F(u*c[4])+F(a*c[0]))
    w = F(F(F(F(high*v)+F(low*b))*F(.2))+perturbation)
    w = F(min(1, max(0, w)))
    smooth = F(F(F(w*F(3))*w)-F(F(F(w+w)*w)*w))
    high = F(F(a*c[3])+F(u*c[7]))
    low = F(F(a*c[1])+F(u*c[5]))
    return [F(F(high*v)+F(low*b)), smooth]


if __name__ == '__main__':
    print('/* Independent NumPy/native terrain patch; synthetic inputs. */')
    print('static const PatchFixture patchFixtures[] = {')
    rows = [(0,0,0,0,0,0,0,0), (5,64,5,64,5,64,5,64),
            (-2,-64,1,63.75,3,128,7,319),
            (.001,-32768,5.125,32767,-3.75,-.125,2.5,127.75)]
    perturbations = [F(-1), F(0), F(.00001), F(.15), F(.5), F(1), F(2)]
    for row,x,z,p in itertools.product(rows, range(4), range(4), perturbations):
        c = list(map(F,row))
        print('{{'+','.join(map(bits,c))+'},'+f'{x},{z},'+bits(p)+',{'
              +','.join(map(bits,sample(c,x,z,p)))+'}},')
    print('};')
