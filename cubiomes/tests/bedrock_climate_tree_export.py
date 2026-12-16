"""Native-transcribed seven-axis traversal on a synthetic ordered tree.

These vectors do not reconstruct the game's biome entries or their order.
"""
import itertools

MASK=(1<<64)-1
SIGN=1<<63


def signed(x):
    x &= MASK
    return x-(1<<64) if x&SIGN else x


def distance(box, point):
    terms=[]
    for (low,high),x in zip(box,point):
        d=x-high if x>=high else low-x if x<low else 0
        terms.append((d*d)&MASK)
    return signed(sum(terms))


def select(nodes,point,cache):
    selected=cache
    best=(1<<63)-1 if cache<0 else distance(nodes[cache][0],point)

    def walk(index):
        nonlocal selected,best
        box,children=nodes[index]
        for child in children:
            score=distance(nodes[child][0],point)
            if score<best:
                if nodes[child][1]:
                    walk(child)
                else:
                    selected,best=child,score
    walk(0)
    return selected


if __name__ == '__main__':
    positions=[[-5,0,0,0,0,0,0],[5,0,0,0,0,0,0],[0,0,0,0,0,0,7],
               [0,5,0,0,0,0,0],[0,-5,0,0,0,0,0],[0,0,5,0,0,0,0],
               [0,0,-5,0,0,0,0],[0,0,0,0,5,0,0],[0,0,0,0,0,5,0]]
    leaves=[([(v,v) for v in p],[]) for p in positions]
    nodes=[None]*4+leaves
    for i,indices in enumerate(([1,2,3],[4,5,6],[7,8,9],[10,11,12])):
        if i==0:
            box=[(min(p[d] for p in positions),max(p[d] for p in positions)) for d in range(7)]
        else:
            box=[(min(nodes[j][0][d][0] for j in indices),max(nodes[j][0][d][1] for j in indices)) for d in range(7)]
        nodes[i]=(box,indices)
    print('/* Synthetic graph, independently transcribed native distance/traversal. */')
    print('static const BedrockClimateTreeNode treeNodes[] = {')
    for box,children in nodes:
        ranges=','.join('{'+f'{a},{b}'+'}' for a,b in box)
        print('{{'+ranges+'},'+f'{children[0] if children else 0},{len(children)},{0 if children else 1}'+'},')
    print('};')
    print('static const TreeFixture treeFixtures[] = {')
    points=[[0]*7]
    for axis,value in itertools.product(range(7),[-7,-3,3,7,3037000500,-(1<<63)]):
        point=[0]*7
        point[axis]=value
        points.append(point)
    points += [[x,y,0,0,0,0,0] for x,y in itertools.product([-6,-2,2,6],repeat=2)]
    for p,cache in itertools.product(points,[-1]+list(range(4,13))):
        coords=','.join('INT64_MIN' if x==-(1<<63) else f'INT64_C({x})' for x in p)
        c='UINT32_MAX' if cache<0 else str(cache)
        print('{{'+coords+'},'+f'{c},{select(nodes,p,cache)}'+'},')
    print('};')
