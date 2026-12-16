"""Compare reference-guided mineshaft layouts with observed city chunks.

Usage: python this_script.py <built-cubiomes-shared-library>
The 1.19 start check is native-audited, but the layout model uses
reference-guided 1.18 rules. Its 1.19 piece placement and heights are unproven.
No saved world is read or changed by this script. The draw ranges assume every
modeled intersecting corridor passes its liquid check and executes before the
city chest. Other structure pieces and earlier city draws are not counted.
"""
import ctypes as c
import json
import sys


class Random(c.Structure):
    _fields_=[("state",c.c_uint32*624),("index",c.c_uint32)]


class Start(c.Structure):
    _fields_=[("seed",c.c_uint32),("eligible",c.c_int)]


class Pos(c.Structure):
    _fields_=[("x",c.c_int),("z",c.c_int)]


class Pos3(c.Structure):
    _fields_=[("x",c.c_int),("y",c.c_int),("z",c.c_int)]


class Piece(c.Structure):
    _fields_=[("type",c.c_int),("rotation",c.c_int),("depth",c.c_int),
              ("minimum",Pos3),("maximum",Pos3),("sections",c.c_int),
              ("rails",c.c_int),("spider",c.c_int)]


class Layout(c.Structure):
    _fields_=[("count",c.c_int),("minimum",Pos3),("maximum",Pos3),
              ("offset",c.c_int),("draws",c.c_uint64)]


def main():
    library=c.CDLL(sys.argv[1])
    start=library.getBedrockMineshaftStartModel
    start.argtypes=[c.c_int,c.c_uint64,c.c_int,c.c_int,c.POINTER(Random),c.POINTER(Start)]
    build=library.buildBedrockMineshaftLayoutModel
    build.argtypes=[c.c_int,Pos,c.c_int,c.c_int,c.POINTER(Random),c.POINTER(Piece),
                    c.c_size_t,c.POINTER(Layout)]
    offsets={(199,-272):527,(199,-271):232,(201,-273):1697,
             (201,-271):1017,(201,-269):409,(202,-273):1388}
    chunks=tuple(offsets)
    totals={chunk:[0,0] for chunk in chunks}
    for x,z in ((202,-272),(203,-271)):
        rng=Random()
        candidate=Start()
        assert start(11900,1,x,z,c.byref(rng),c.byref(candidate))==0
        assert candidate.eligible
        pieces=(Piece*4096)()
        layout=Layout()
        assert build(11900,Pos(16*x+2,16*z+2),-64,63,c.byref(rng),
                     pieces,4096,c.byref(layout))==0
        counts=[]
        for cx,cz in chunks:
            hits=[piece for piece in pieces[:layout.count]
                  if piece.minimum.x<=cx*16+15 and piece.maximum.x>=cx*16
                  and piece.minimum.z<=cz*16+15 and piece.maximum.z>=cz*16]
            corridors=[piece for piece in hits if piece.type==1]
            # Ceiling is unconditional after the liquid check. Spider
            # interiors add 30 words per section. Supports, webs, rails and
            # spawner attempts are bounded using their placement-time masks.
            minimum=sum(p.sections*(45 if p.spider else 15) for p in corridors)
            maximum=sum(p.sections*((45 if p.spider else 15)+11+
                                   (5 if p.rails else 0)+(1 if p.spider else 0))
                        for p in corridors)
            totals[(cx,cz)][0]+=minimum
            totals[(cx,cz)][1]+=maximum
            counts.append({"chunk":[cx,cz],"pieces":len(hits),
                           "corridors":len(corridors),"draw_range":[minimum,maximum]})
        print(json.dumps({"start":[x,z],"seed":candidate.seed,
                          "piece_count":layout.count,
                          "height":[layout.minimum.y,layout.maximum.y],
                          "intersections":counts}))
    for chunk in chunks:
        lo,hi=totals[chunk]
        print(json.dumps({"chunk":chunk,"conditional_corridor_draw_range":[lo,hi],
                          "observed_chest_offset":offsets[chunk],
                          "within_range":lo<=offsets[chunk]<=hi}))


if __name__=="__main__":
    main()
