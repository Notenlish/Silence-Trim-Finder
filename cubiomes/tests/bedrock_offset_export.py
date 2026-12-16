"""Pinned native offset construction, independent NumPy float32 arithmetic.

Transcribed from 0x3213280, 0x3214510, 0x3214570, 0x3216220,
0x32174a0; no world-noise inputs or game observations.
"""
import numpy as np
from bedrock_spline_export import F, node, evaluate, bits


def height(w, f):
    half = F(F(F(1)-f)*F(.5))
    scale = F(F(1)-half)
    affine = F(F(w*F(.460829496383667))+F(.539170503616333))
    return max(F(F(affine*scale)-half),F(-.2222) if w < F(-.7) else F(0))


def ridge(f, raised):
    half = F(F(F(1)-f)*F(.5))
    scale = F(F(1)-half)
    low = max(F(F(scale*F(.07834099233150482))-half),F(-.2222))
    high = max(F(scale-half),F(0))
    crossing = F(F(F(F(2.17)/scale)*half)-F(1.17))
    if F(-.65) < crossing < F(1):
        p, q, r = height(F(-.75),f),height(F(-.65),f),height(crossing,f)
        slope = F(F(high-r)/F(F(1)-crossing))
        return node(2,[-1,-.75,-.65,F(crossing-F(.01)),crossing,1],
                    [F(F(p-low)*F(4)),0,0,0,slope,slope],[low,p,q,r,r,high])
    slope = F(F(high-low)*F(.5))
    if raised:
        return node(2,[-1,0,1],[0,slope,slope],[max(low,F(.2)),F(low+slope),high])
    return node(2,[-1,1],[slope,slope],[low,high])


def flat(values, minimum):
    a,b,c,d,e = map(F,values)
    first = max(F(F(b-a)*F(.5)),F(minimum))
    middle = F(F(c-b)*F(5))
    delta = F(d-c)
    return node(2,[-1,-.4,0,.4,1],
                [first,min(first,middle),middle,F(delta+delta),F(F(e-d)*F(.7))],
                [a,b,c,d,e])


def land(params, raised):
    a,b,c,d,e,f = map(F,params)
    half,top = F(d*F(.5)),F(d*F(.6))
    first = ridge(F(F(d*F(.8999999761581421))+F(.6)),raised)
    second = ridge(F(F(d*F(.3999999761581421))+F(.6)),raised)
    third = ridge(d,raised)
    fourth = flat([F(a-F(.15)),half,half,half,top],.5)
    fifth = flat([a,F(e*d),F(b*d),half,top],.5)
    sixth = flat([a,e,e,b,c],.5)
    extra = node(2,[-1,-.4,0],[0,0,0],[a,sixth,F(c+F(.07))])
    knots = [-.85,-.7,-.4,-.35,-.1,.2]
    values = [first,second,third,fourth,fifth,sixth]
    if raised:
        knots += [.4,.45,.55,.58]
        values += [sixth,extra,extra,sixth]
    knots += [.7]
    values += [flat([-.02,f,f,b,c],0)]
    return node(1,knots,[0]*len(knots),values)


def graph():
    a = land([-.15,0,0,.1,0,-.03],False)
    b = land([-.1,.03,.1,.1,.01,-.03],False)
    c = land([-.1,.03,.1,.7,.01,-.03],True)
    d = land([-.05,.03,.1,1,.01,.01],True)
    return node(0,[-1.1,-1.02,-.51,-.44,-.18,-.16,-.15,-.1,.25,1],
                [0]*10,[F(.044),F(-.2222),F(-.2222),F(-.12),F(-.12),a,a,b,c,d])


if __name__ == '__main__':
    root = graph()
    print('/* Native-transcribed offset graph, NumPy float32; no world observations. */')
    print('static const FactorFixture offsetFixtures[] = {')
    for c in [-1.2,-1.1,-1.02,-.51,-.44,-.18,-.16,-.155,-.15,-.125,-.1,0,.25,.5,1,1.2]:
        for e in [-1,-.85,-.7,-.4,-.35,-.1,.2,.4,.45,.5,.55,.58,.7,.9]:
            for r in [-1.2,-1,-.75,-.65,-.4,0,.4,.60545456,.6054547,.9,1,1.2]:
                coords=np.array([c,e,r,0],dtype=np.float32)
                raw=','.join(f'0x{bits(x):08x}U' for x in coords)
                print(f'{{{{{raw}}},0x{bits(evaluate(root,coords)):08x}U}},')
    print('};')
