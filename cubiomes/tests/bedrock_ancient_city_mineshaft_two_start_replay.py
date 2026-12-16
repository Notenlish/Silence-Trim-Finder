"""Conditional two-mineshaft RNG replay for seed 1, chunk (199,-272).

Usage: python -B this_script.py <built-shared-library>
Requires NumPy. Inputs are modeled pieces plus roof, web-height and rail-floor
observations from raw saved SSTs. The saved world is not a placement-time
snapshot; starts, order, liquid tests and other RNG consumers are unproven.
This diagnostic deliberately reports mismatches, not a seed prediction.
"""
import ctypes as c
import itertools
import json
import sys
import numpy as np


def main():
    library=c.CDLL(sys.argv[1])
    population=library.getBedrockStructurePopulationSeedModel
    population.argtypes=[c.c_int,c.c_uint64,c.c_int,c.c_int,c.POINTER(c.c_uint32)]
    seed=c.c_uint32()
    assert population(11830,1,199,-272,c.byref(seed))==0
    raw=np.random.RandomState(seed.value).randint(0,2**32,size=800,dtype=np.uint32)
    # (piece index, sections, saved roof mask, assumed eligible rail count).
    # Every web height check is assumed to pass; other piece types are omitted.
    groups=[[(45,4,15,0),(48,4,15,3)],
            [(13,4,7,9),(14,3,7,10),(21,2,3,0),(22,3,7,0)]]

    def replay(order, piece48_rails=3, prior_draws=0, upper_roofs=None, upper_webs=None):
        cursor=prior_draws
        exits=[]
        piece48_rolls=[]
        lower_rails=[]
        for group in order:
            for piece,sections,roof_mask,rails in groups[group]:
                if group==0 and upper_roofs is not None:
                    roof_mask=upper_roofs[0 if piece==45 else 1]
                cursor+=15*sections
                for section in range(sections):
                    if roof_mask & (1<<section):
                        cursor+=3 if int(raw[cursor])%4 else 1
                    if group==0 and upper_webs is not None:
                        cursor+=((upper_webs[0 if piece==45 else 1]>>(8*section))&255).bit_count()
                    else:
                        cursor+=8
                count=piece48_rails if group==0 and piece==48 else rails
                if group==0 and piece==48:
                    piece48_rolls=["rail" if np.float32(int(raw[cursor+i])/2**32)<np.float32(.7)
                                   else "air" for i in range(count)]
                if group==1 and piece in (13,14):
                    lower_rails.append({"piece":piece,"entry":cursor,
                        "rolls":["rail" if np.float32(int(raw[cursor+i])/2**32)<np.float32(.7)
                                 else "air" for i in range(count)]})
                cursor+=count
                exits.append([group,piece,cursor])
        return {"start_order":order,"prior_draws":prior_draws,"piece48_rail_draws":piece48_rails,
                "exit_offset":cursor,"next_seed":int(raw[cursor])>>1,
                "piece48_rolls":piece48_rolls,"lower_rails":lower_rails,
                "corridor_exits":exits}

    for order in ((0,1),(1,0)):
        print(json.dumps(replay(order)))
    # Sensitivity only: the saved floor has three solid cells, but changing
    # the last corridor to one draw can account for the two-word difference.
    print(json.dumps({"hypothetical":True,**replay((1,0),1)}))
    print(json.dumps({"observed_offset":527,"observed_seed":275800251}))
    matches=[]
    for order in ((0,1),(1,0)):
        for prior in range(51):
            trial=replay(order,prior_draws=prior)
            if trial["exit_offset"]==527 and trial["piece48_rolls"]==["rail","rail","air"]:
                matches.append({"start_order":order,"prior_draws":prior})
    print(json.dumps({"search_prior_draws":[0,50],"offset_and_rail_matches":matches}))
    roof_matches=[]
    for roof45 in range(16):
        for roof48 in range(16):
            trial=replay((1,0),upper_roofs=(roof45,roof48))
            if trial["exit_offset"]==527 and trial["piece48_rolls"]==["rail","rail","air"]:
                roof_matches.append([roof45,roof48])
    print(json.dumps({"upper_roof_mask_matches":roof_matches,
                      "saved_upper_roof_masks":[15,15]}))
    # Compute roof and web eligibility from fixed source-chunk availability.
    # Query geometry is reference-guided; a loaded source is assumed to have
    # the saved non-air roof and passing height data. Current chunk is loaded.
    neighbors=[(197,-272),(198,-272),(199,-273),(200,-273),(200,-272)]
    probes=((0,2),(2,1),(0,3),(2,3),(0,0),(2,0),(0,4),(2,4))
    availability_matches=[]
    for flags in itertools.product((False,True),repeat=len(neighbors)):
        loaded={(199,-272)}|{pos for pos,flag in zip(neighbors,flags) if flag}
        roof_masks=[]
        web_masks=[]
        for max_x,min_z in ((3207,-4354),(3186,-4350)):
            roof=web=0
            for section in range(4):
                world_x=max_x-(2+5*section)
                if all((world_x//16,(min_z+x)//16) in loaded for x in range(3)):
                    roof|=1<<section
                for bit,(x,z) in enumerate(probes):
                    if ((max_x-(5*section+z))//16,(min_z+x)//16) in loaded:
                        web|=1<<(8*section+bit)
            roof_masks.append(roof)
            web_masks.append(web)
        trial=replay((1,0),upper_roofs=roof_masks,upper_webs=web_masks)
        if trial["exit_offset"]==527 and trial["piece48_rolls"]==["rail","rail","air"]:
            availability_matches.append({"available":[pos for pos,flag in zip(neighbors,flags) if flag],
                                         "unavailable":[pos for pos,flag in zip(neighbors,flags) if not flag],
                                         "roof_masks":roof_masks,"web_masks":web_masks})
    print(json.dumps({"fixed_availability_matches":availability_matches}))
    expected_lower={13:["air"]+["rail"]*7+["air"],
                    14:["rail","air","rail","air","air","rail","rail","air","air","rail"]}
    for order in ((0,1),(1,0)):
        trial=replay(order)
        print(json.dumps({"start_order":order,"lower_rail_matches":
            [row["piece"] for row in trial["lower_rails"] if row["rolls"]==expected_lower[row["piece"]]]}))


if __name__=="__main__":
    main()
