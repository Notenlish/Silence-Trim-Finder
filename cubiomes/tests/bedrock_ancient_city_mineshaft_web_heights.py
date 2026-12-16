"""Compare modeled corridor web probes with raw saved 1.19 height records.

Usage: python -B this_script.py <built-shared-library> <world-db-directory>
The layout and local-to-world transforms are reference-guided, not verified
native 1.19 pieces. SST records can be stale or missing; the manifest and WAL
are not read. A saved chunk need not have been loaded, or have had this height
at population time. The result is evidence, not a world-to-chest prediction.
"""
import ctypes as c
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

from bedrock_ancient_city_mineshaft_overlap_model import Random, Start, Pos, Piece, Layout
from bedrock_ancient_city_overlap_probe import table_entries


def main():
    db = Path(sys.argv[2])
    if not db.is_dir():
        raise ValueError("world database directory does not exist")
    heights = {}
    for path in sorted(db.iterdir()):
        if path.suffix not in (".ldb", ".sst"):
            continue
        for key, value in table_entries(path.read_bytes()):
            if len(key) != 17 or key[8] != 0x2b:
                continue
            chunk = struct.unpack_from("<ii", key)
            trailer = int.from_bytes(key[-8:], "little")
            if chunk not in heights or trailer > heights[chunk][0]:
                values = struct.unpack_from("<256h", value) if len(value) >= 512 else None
                heights[chunk] = (trailer, values)

    library = c.CDLL(sys.argv[1])
    start = library.getBedrockMineshaftStartModel
    start.argtypes = [c.c_int,c.c_uint64,c.c_int,c.c_int,c.POINTER(Random),c.POINTER(Start)]
    build = library.buildBedrockMineshaftLayoutModel
    build.argtypes = [c.c_int,Pos,c.c_int,c.c_int,c.POINTER(Random),c.POINTER(Piece),
                      c.c_size_t,c.POINTER(Layout)]
    chunks = {(199,-272),(199,-271),(201,-273),(201,-271),(201,-269),(202,-273)}
    # Native 1.19 helper receives local X and Z in this order; it probes
    # local Y=2 plus one. The local Z values repeat every five-block section.
    web_probes = ((0,2),(2,1),(0,3),(2,3),(0,0),(2,0),(0,4),(2,4))
    counts = defaultdict(Counter)
    for start_x,start_z in ((202,-272),(203,-271)):
        rng, candidate, layout = Random(), Start(), Layout()
        assert start(11900,1,start_x,start_z,c.byref(rng),c.byref(candidate)) == 0
        assert candidate.eligible
        pieces = (Piece*4096)()
        assert build(11900,Pos(16*start_x+2,16*start_z+2),-64,63,c.byref(rng),
                     pieces,4096,c.byref(layout)) == 0
        for cx,cz in chunks:
            for piece in pieces[:layout.count]:
                if (piece.type != 1 or piece.minimum.x > cx*16+15 or
                    piece.maximum.x < cx*16 or piece.minimum.z > cz*16+15 or
                    piece.maximum.z < cz*16):
                    continue
                for section in range(piece.sections):
                    for local_x,local_z in web_probes:
                        local_z += 5*section
                        if piece.rotation == 0:
                            x,z = piece.minimum.x+local_x,piece.maximum.z-local_z
                        elif piece.rotation == 1:
                            x,z = piece.minimum.x+local_z,piece.minimum.z+local_x
                        elif piece.rotation == 2:
                            x,z = piece.minimum.x+local_x,piece.minimum.z+local_z
                        else:
                            x,z = piece.maximum.x-local_z,piece.minimum.z+local_x
                        source = (x//16,z//16)
                        if source != (cx,cz):
                            counts[(cx,cz)]["outside_population_chunk"] += 1
                        record = heights.get(source)
                        if record is None or record[0] & 0xff != 1 or record[1] is None:
                            counts[(cx,cz)]["missing"] += 1
                            continue
                        height = record[1][((z & 15)<<4) | (x & 15)]
                        # The assumed world range is [-64,320).
                        rejected = piece.minimum.y+3+64 >= height
                        counts[(cx,cz)]["rejected" if rejected else "eligible"] += 1
    for chunk in sorted(chunks):
        print(json.dumps({"chunk":chunk, **counts[chunk]}))


if __name__ == "__main__":
    main()
