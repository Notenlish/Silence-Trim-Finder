"""Inspect saved blocks at modeled 1.19 mineshaft corridor roof positions.

Usage: python -B this_script.py <built-shared-library> <world-db-directory>
Requires nbtlib. This reads raw SST records, not a LevelDB snapshot: blocks
may be stale, deleted, missing, or changed since population. Layout and
transforms are reference-guided. Missing/unsupported subchunks are unknown,
never assumed air. This does not predict actual placement-time roof tests.
"""
import ctypes as c
import io
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

import nbtlib
from bedrock_ancient_city_mineshaft_overlap_model import Random, Start, Pos, Piece, Layout
from bedrock_ancient_city_overlap_probe import table_entries


def block_names(value, indices):
    """Decode the first persisted block layer at selected local indices."""
    if len(value) < 4 or value[0] != 9 or value[1] < 1:
        raise ValueError("unsupported subchunk format")
    header = value[3]
    bits = header >> 1
    if header & 1 or bits not in (1,2,3,4,5,6,8,16):
        raise ValueError("unsupported block palette")
    per_word = 32 // bits
    words = (4096 + per_word - 1) // per_word
    palette_offset = 4 + 4*words
    if palette_offset+4 > len(value):
        raise ValueError("truncated block indices")
    count = struct.unpack_from("<I", value, palette_offset)[0]
    if not 1 <= count <= 4096:
        raise ValueError("invalid block palette count")
    stream = io.BytesIO(value[palette_offset+4:])
    palette = [str(nbtlib.File.parse(stream,byteorder="little").get("name", ""))
               for _ in range(count)]
    if any(not name for name in palette):
        raise ValueError("missing block palette name")
    result = {}
    for index in indices:
        word = struct.unpack_from("<I", value, 4+4*(index//per_word))[0]
        entry = (word >> ((index%per_word)*bits)) & ((1<<bits)-1)
        if entry >= count:
            raise ValueError("block palette index out of bounds")
        result[index] = palette[entry]
    return result


def main():
    library = c.CDLL(sys.argv[1])
    db = Path(sys.argv[2])
    if not db.is_dir():
        raise ValueError("world database directory does not exist")
    start = library.getBedrockMineshaftStartModel
    start.argtypes = [c.c_int,c.c_uint64,c.c_int,c.c_int,c.POINTER(Random),c.POINTER(Start)]
    build = library.buildBedrockMineshaftLayoutModel
    build.argtypes = [c.c_int,Pos,c.c_int,c.c_int,c.POINTER(Random),c.POINTER(Piece),
                      c.c_size_t,c.POINTER(Layout)]
    chunks = {(199,-272),(199,-271),(201,-273),(201,-271),(201,-269),(202,-273)}
    rows = defaultdict(list)
    needed = defaultdict(set)
    for sx,sz in ((202,-272),(203,-271)):
        rng,candidate,layout = Random(),Start(),Layout()
        assert start(11900,1,sx,sz,c.byref(rng),c.byref(candidate)) == 0 and candidate.eligible
        pieces = (Piece*4096)()
        assert build(11900,Pos(16*sx+2,16*sz+2),-64,63,c.byref(rng),
                     pieces,4096,c.byref(layout)) == 0
        for cx,cz in chunks:
            for piece_index,piece in enumerate(pieces[:layout.count]):
                if (piece.type != 1 or piece.minimum.x > cx*16+15 or piece.maximum.x < cx*16 or
                    piece.minimum.z > cz*16+15 or piece.maximum.z < cz*16):
                    continue
                for section in range(piece.sections):
                    row=[]
                    for local_x in range(3):
                        local_z=2+5*section
                        if piece.rotation == 0:
                            x,z=piece.minimum.x+local_x,piece.maximum.z-local_z
                        elif piece.rotation == 1:
                            x,z=piece.minimum.x+local_z,piece.minimum.z+local_x
                        elif piece.rotation == 2:
                            x,z=piece.minimum.x+local_x,piece.minimum.z+local_z
                        else:
                            x,z=piece.maximum.x-local_z,piece.minimum.z+local_x
                        y=piece.minimum.y+3
                        key=(x//16,z//16,y//16)
                        index=((x&15)<<8)|((z&15)<<4)|(y&15)
                        needed[key].add(index)
                        row.append((key,index))
                    rows[(cx,cz)].append((sx,sz,piece_index,section,row))
    records={}
    for path in sorted(db.iterdir()):
        if path.suffix not in (".ldb", ".sst"):
            continue
        for key,value in table_entries(path.read_bytes()):
            if len(key)!=18 or key[8]!=0x2f:
                continue
            coords=(*struct.unpack_from('<ii',key),struct.unpack_from('<b',key,9)[0])
            if coords not in needed:
                continue
            trailer=int.from_bytes(key[-8:],"little")
            if coords not in records or trailer > records[coords][0]:
                records[coords]=(trailer,value)
    blocks={}
    for key,indices in needed.items():
        record=records.get(key)
        if record is None or record[0]&255 != 1:
            continue
        try:
            blocks[key]=block_names(record[1],indices)
        except (ValueError,TypeError,KeyError,IndexError,EOFError,struct.error):
            pass
    for chunk in sorted(chunks):
        result=Counter()
        for sx,sz,piece_index,section,row in rows[chunk]:
            names=[blocks.get(key,{}).get(index) for key,index in row]
            if "minecraft:air" in names:
                result["has_air"]+=1
            elif None in names:
                result["unknown"]+=1
            else:
                result["no_air"]+=1
            if "--details" in sys.argv[3:]:
                positions=[[key[0]*16+(index>>8), key[2]*16+(index&15),
                            key[1]*16+((index>>4)&15)] for key,index in row]
                print(json.dumps({"chunk":chunk,"start":[sx,sz],"piece":piece_index,
                                  "section":section,"roof_positions":positions,
                                  "roof_blocks":names}))
        print(json.dumps({"chunk":chunk,**result}))


if __name__ == "__main__":
    main()
