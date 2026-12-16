"""Read five saved rail/floor pairs used in the seed-1 city replay.

Usage: python -B this_script.py <world-db-directory> [--two-start|--two-start-lower]
Requires nbtlib. This reads raw SST records, not a LevelDB snapshot; later
generation, player actions, stale records or an unread WAL can alter results.
It does not establish placement-time floor, height or chunk availability.
"""
import json
import struct
import sys
from pathlib import Path
from bedrock_ancient_city_overlap_probe import table_entries
from bedrock_ancient_city_mineshaft_roof_probe import block_names


def main():
    db=Path(sys.argv[1])
    if not db.is_dir():
        raise ValueError("world database directory does not exist")
    if "--two-start-lower" in sys.argv[2:]:
        positions=([(x,y,-4348) for x in range(3199,3190,-1) for y in (-4,-3)] +
                   [(3192,y,z) for z in range(-4346,-4336) for y in (-3,-2)])
    elif "--two-start" in sys.argv[2:]:
        positions=[(x,y,-4349) for x in (3186,3185,3184) for y in (20,21)]
    else:
        positions=[(3192,y,z) for z in range(-4336,-4331) for y in (-3,-2)]
    needed={(x//16,z//16,y//16) for x,y,z in positions}
    records={}
    for path in sorted(db.iterdir()):
        if path.suffix not in (".ldb", ".sst"):
            continue
        for key,value in table_entries(path.read_bytes()):
            if len(key)!=18 or key[8]!=0x2f:
                continue
            coords=(*struct.unpack_from('<ii',key),struct.unpack_from('<b',key,9)[0])
            trailer=int.from_bytes(key[-8:],"little")
            if coords in needed and (coords not in records or trailer>records[coords][0]):
                records[coords]=(trailer,value)
    for x,y,z in positions:
        record=records.get((x//16,z//16,y//16))
        name=None
        if record is not None and record[0]&255==1:
            index=((x&15)<<8)|((z&15)<<4)|(y&15)
            try:
                name=block_names(record[1],[index])[index]
            except (ValueError,TypeError,KeyError,IndexError,EOFError,struct.error):
                pass
        print(json.dumps({"position":[x,y,z],"block":name}))


if __name__ == "__main__":
    main()
