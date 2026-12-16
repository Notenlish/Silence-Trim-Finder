"""Native-transcribed factor graph vectors; no world/noise initialization implied.

Outer graph: 0x3213dd1..0x3213fdb; child construction: 0x3214b30..0x32160fe.
Axes use the native getters registered at 0xa8e370/410/4c0/560.
See docs/bedrock-strongholds.md for point/branch audit addresses.
"""
import numpy as np
from bedrock_spline_export import F, node, evaluate, bits


def curve(axis, knots, values):
    return node(axis,knots,[0]*len(knots),values)


def branch(v, high):
    v=F(v)
    # Native base at 0x3214b92..0x3214d24 and two narrow weirdness curves
    # at 0x3214dea..0x3214efe / 0x3215193..0x32152ad.
    base=curve(3,[-.2,.2],[F(6.3),v])
    narrow_a=curve(3,[-.05,.05],[F(6.3),F(2.67)])
    narrow_b=curve(3,[-.05,.05],[F(2.67),F(6.3)])
    knots=[-.6,-.5,-.35,-.25,-.1,.03]
    values=[base,narrow_a,base,base,narrow_b,base]
    if high:
        # Native higher branch 0x32154da..0x3215ab2.
        small=curve(3,[0,.1],[v,F(.625)])
        ridge=curve(2,[-.9,-.69],[v,small])
        knots += [.35,.45,.55,.62]
        values += [v,ridge,ridge,v]
    else:
        # Native lower branch 0x3215b01..0x3215fa3.
        low=curve(2,[-.7,-.15],[base,F(1.37)])
        high_ridge=curve(2,[.45,.7],[base,F(1.56)])
        knots += [.05,.4,.45,.55,.58]
        values += [high_ridge,high_ridge,low,low,v]
    return curve(1,knots,values)


if __name__ == '__main__':
    root=curve(0,[-.19,-.15,-.1,.03,.06],
               [F(3.95),branch(6.25,True),branch(5.47,True),
                branch(5.08,True),branch(4.69,False)])
    print('/* Native-transcribed factor graph; NumPy float evaluation, no noise/game observations. */')
    print('static const FactorFixture factorFixtures[] = {')
    # All outer knots, both branch interiors, every erosion knot and raw
    # weirdness transitions. Folded ridge is independently derived from w.
    for c in [-.3,-.19,-.17,-.15,-.125,-.1,0,.03,.045,.06,.4]:
        for e in [-.7,-.6,-.5,-.35,-.25,-.1,.03,.05,.35,.4,.45,.55,.58,.62,.8]:
            for w in [-.95,-.7,-.2,-.05,0,.05,.1,.2,.9]:
                w=F(w)
                ridge=F(abs(w)-F(.6666667))
                ridge=F(abs(ridge)-F(.33333334))
                ridge=F(-F(ridge*F(3)))
                coords=np.array([c,e,ridge,w],dtype=np.float32)
                text=','.join(f'0x{bits(x):08x}U' for x in coords)
                print(f'{{{{{text}}},0x{bits(evaluate(root,coords)):08x}U}},')
    print('};')
