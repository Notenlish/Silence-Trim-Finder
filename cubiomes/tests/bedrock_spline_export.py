"""Independent NumPy/native Hermite vectors on synthetic nested spline graphs."""
import numpy as np
F = np.float32


def node(axis, knots, derivatives, values):
    return axis, np.array(knots,dtype=np.float32), np.array(derivatives,dtype=np.float32), values


flat = node(0,[-1,0,1],[0,0,0],[F(1e10),F(.125),F(2)])
inner = node(2,[-2,.4,1.6],[.5,.1,-.25],[F(1e10),F(.125),F(-20)])
left = node(1,[-1,.2,.9],[.3,-.8,.125],[F(3),F(-.7),F(10)])
right = node(3,[-1,.3,1.5],[0,.2,-.5],[F(2),inner,F(-4)])
nested = node(0,[-.75,0,1.25],[.3,-.8,.125],[left,F(-3.25),right])


def evaluate(n, coords):
    if not isinstance(n, tuple):
        return n
    axis, knots, derivatives, values = n
    x = coords[axis]
    i = int(np.searchsorted(knots,x,side='right'))
    if i == 0 or i == len(knots):
        j = 0 if i == 0 else i-1
        return F(F(F(x-knots[j])*derivatives[j])+evaluate(values[j],coords))
    a,b = evaluate(values[i-1],coords),evaluate(values[i],coords)
    w = F(knots[i]-knots[i-1])
    t = F(F(x-knots[i-1])/w)
    d = F(b-a)
    p,q = F(F(w*derivatives[i-1])-d),F(d-F(w*derivatives[i]))
    linear = F(F(d*t)+a)
    correction = F(F(F(q-p)*t)+p)
    weight = F(F(F(1)-t)*t)
    return F(F(correction*weight)+linear)


def bits(v):
    return int(np.asarray(v,dtype=np.float32).view(np.uint32))


if __name__ == '__main__':
    print('/* NumPy/native evaluation on synthetic graphs, not native graph parity. */')
    print('static const SplineFixture splineFixtures[] = {')
    count=0
    for mode,graph in enumerate((flat,nested)):
        for axis in range(4):
            for knot in (-1,0,.2,.4,1.25,2):
                for v in (np.nextafter(F(knot),F(-np.inf)),F(knot),np.nextafter(F(knot),F(np.inf))):
                    coords=np.array([.7,.2,.4,.3],dtype=np.float32)
                    coords[axis]=v
                    c=','.join(f'0x{bits(x):08x}U' for x in coords)
                    print(f'{{{mode},{{{c}}},0x{bits(evaluate(graph,coords)):08x}U}},')
                    count+=1
    print('};')
