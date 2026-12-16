"""Test a chunk-availability-only explanation for two modeled roof masks.

Usage: python -B this_script.py <built-shared-library> <world-db-directory>
Assumes saved non-air blocks match population-time blocks and each source
chunk has a fixed available/unavailable state during both corridors, with an
unavailable chunk read as air, as in the audited 1.19 population block source. The
world scan is raw SST only, and the piece layout is reference-guided.
Results do not establish actual availability or rule out terrain changes.
"""
import itertools
import json
import subprocess
import sys
from pathlib import Path


def main():
    probe=Path(__file__).with_name('bedrock_ancient_city_mineshaft_roof_probe.py')
    output=subprocess.check_output([sys.executable,'-B',str(probe),sys.argv[1],
                                    sys.argv[2],'--details'],text=True)
    rows={45:{},48:{}}
    for line in output.splitlines():
        value=json.loads(line)
        if (value.get('chunk')!=[199,-272] or value.get('start')!=[202,-272] or
            value.get('piece') not in rows):
            continue
        if any(name is None or name=='minecraft:air' for name in value['roof_blocks']):
            raise ValueError('saved roof row missing or contains air')
        rows[value['piece']][value['section']]={
            (x//16,z//16) for x,_,z in value['roof_positions']}
    if any(set(sections)!=set(range(4)) for sections in rows.values()):
        raise ValueError('missing modeled roof rows')
    all_chunks=set().union(*(sources for sections in rows.values() for sources in sections.values()))
    current=(199,-272)
    neighbors=sorted(all_chunks-{current})
    possible=set()
    for bits in itertools.product((False,True),repeat=len(neighbors)):
        loaded={current}|{chunk for chunk,flag in zip(neighbors,bits) if flag}
        masks=[]
        for piece in (45,48):
            masks.append(sum(1<<section for section,sources in rows[piece].items()
                             if sources <= loaded))
        possible.add(tuple(masks))
    matching={(13,7),(13,11),(14,7),(14,11)}
    print(json.dumps({'roof_source_chunks':{str(piece):{str(s):sorted(v) for s,v in sections.items()}
                                            for piece,sections in rows.items()},
                      'neighbor_chunks':neighbors,
                      'possible_masks':sorted(possible),
                      'matching_masks_reachable':sorted(possible & matching)}))


if __name__=='__main__':
    main()
