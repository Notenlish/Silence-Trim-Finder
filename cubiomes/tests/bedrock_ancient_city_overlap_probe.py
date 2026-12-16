"""Inspect raw saved subchunk palettes around observed ancient cities.

Usage: python tests/bedrock_ancient_city_overlap_probe.py <world-db-directory> [--first-city]

This is a read-only SST scan, not a LevelDB snapshot: records can be stale,
deleted, duplicated or missing. A palette name can remain after its last block
is replaced. The results are evidence of possible mineshaft overlap, not proof
of current blocks, structure identity, placement order, or RNG consumption.
Absence of a palette name does not prove a structure is absent either.
"""
import argparse
import json
import struct
from collections import defaultdict
from pathlib import Path

from bedrock_ancient_city_world_scan import entries, read_block, varint


CHUNKS = {(199, -271), (199, -272), (201, -271), (201, -269),
          (201, -273), (202, -273)}
FIRST_CITY_CHUNKS = {(-107, -110), (-107, -109), (-106, -112), (-107, -112)}
TERMS = (b"minecraft:rail", b"minecraft:planks", b"minecraft:fence",
         b"minecraft:web", b"minecraft:torch")
FIRST_CITY_TERMS = TERMS + (b"minecraft:stonebrick", b"minecraft:stone_bricks",
                           b"minecraft:iron_bars", b"minecraft:bookshelf")


def table_entries(data):
    if len(data) < 48 or data[-8:] != bytes.fromhex("57 fb 80 8b 24 75 47 db"):
        raise ValueError("invalid LevelDB table footer")
    footer = data[-48:]
    _, i = varint(footer, 0)
    _, i = varint(footer, i)
    offset, i = varint(footer, i)
    size, _ = varint(footer, i)
    for _, handle in entries(read_block(data, offset, size)):
        offset, i = varint(handle, 0)
        size, _ = varint(handle, i)
        yield from entries(read_block(data, offset, size))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("db", type=Path)
    parser.add_argument("--first-city", action="store_true",
                        help="inspect the first city's four mismatched chunks")
    parser.add_argument("--heights", action="store_true",
                        help="also print raw saved height-map ranges")
    args = parser.parse_args()
    if not args.db.is_dir():
        parser.error("db must be an existing directory")
    found = defaultdict(set)
    chunks = FIRST_CITY_CHUNKS if args.first_city else CHUNKS
    terms = FIRST_CITY_TERMS if args.first_city else TERMS
    for path in sorted(args.db.iterdir()):
        if path.suffix not in (".ldb", ".sst"):
            continue
        try:
            for key, value in table_entries(path.read_bytes()):
                if args.heights and len(key) == 17 and key[8] == 0x2b:
                    chunk = struct.unpack_from("<ii", key)
                    if chunk in chunks and len(value) >= 512:
                        heights = struct.unpack_from("<256h", value)
                        print(json.dumps({"chunk": chunk, "file": path.name,
                            "height_min": min(heights), "height_max": max(heights)}))
                    continue
                # Nine-byte dimensionless chunk key plus the eight-byte
                # LevelDB internal trailer. 0x2f is a subchunk record.
                if len(key) != 18 or key[8] != 0x2f:
                    continue
                chunk = struct.unpack_from("<ii", key)
                if chunk not in chunks:
                    continue
                subchunk = struct.unpack("<b", key[9:10])[0]
                for term in terms:
                    if term in value:
                        found[chunk].add((subchunk, term.decode("ascii")))
        except (OSError, ValueError, struct.error) as error:
            print(json.dumps({"file": path.name, "error": str(error)}))
    for chunk in sorted(chunks):
        print(json.dumps({"chunk": chunk, "matches": sorted(found[chunk])}))


if __name__ == "__main__":
    main()
