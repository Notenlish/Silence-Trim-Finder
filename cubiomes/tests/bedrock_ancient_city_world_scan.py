"""Find ancient-city chest observations in Bedrock LevelDB files, read-only.

Usage: python tests/bedrock_ancient_city_world_scan.py <world-db-directory>
Requires nbtlib. This scans raw SST values and WAL bytes, not a LevelDB snapshot:
records can be stale, deleted, duplicated, truncated, or missed. In particular,
it must not be used to infer that a chest is absent from the current world.
It prints positions, loot-table seeds and item metadata for matching chests.
"""
import argparse
import io
import json
import struct
import zlib
from pathlib import Path

import nbtlib


def varint(data, offset):
    value = 0
    for shift in range(0, 64, 7):
        if offset >= len(data):
            raise ValueError("truncated varint")
        byte = data[offset]
        offset += 1
        value |= (byte & 127) << shift
        if byte < 128:
            return value, offset
    raise ValueError("oversized varint")


def read_block(data, offset, size):
    if offset + size + 5 > len(data):
        raise ValueError("truncated table block")
    payload, codec = data[offset:offset + size], data[offset + size]
    if codec == 0:
        return payload
    if codec in (2, 4):
        for wbits in (-15, 15):
            try:
                return zlib.decompress(payload, wbits)
            except zlib.error:
                pass
    raise ValueError(f"unsupported or invalid table block codec {codec}")


def entries(block):
    if len(block) < 4:
        raise ValueError("truncated table block")
    restarts = struct.unpack_from("<I", block, len(block) - 4)[0]
    end = len(block) - 4 - 4 * restarts
    if end < 0:
        raise ValueError("invalid restart array")
    offset, previous = 0, b""
    while offset < end:
        common, offset = varint(block, offset)
        suffix, offset = varint(block, offset)
        length, offset = varint(block, offset)
        if common > len(previous) or offset + suffix + length > end:
            raise ValueError("invalid table entry")
        key = previous[:common] + block[offset:offset + suffix]
        offset += suffix
        value = block[offset:offset + length]
        offset += length
        previous = key
        yield key, value


def table_values(data):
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
        yield from (value for _, value in entries(read_block(data, offset, size)))


def chest_records(payload):
    offset = 0
    while True:
        offset = payload.find(b"\x0a\x00\x00", offset)
        if offset < 0:
            return
        try:
            tag = nbtlib.File.parse(io.BytesIO(payload[offset:]), byteorder="little")
            if str(tag.get("id", "")) != "Chest" or not all(k in tag for k in ("x", "y", "z")):
                offset += 3
                continue
            loot = str(tag.get("LootTable", ""))
            items = []
            selected = False
            for item in tag.get("Items", []):
                name = str(item.get("Name", ""))
                if name in ("minecraft:suspicious_stew", "minecraft:enchanted_book", "minecraft:potion"):
                    selected = True
                items.append(item.unpack())
            if "ancient_city" in loot or selected:
                yield {"pos": [int(tag[k]) for k in ("x", "y", "z")],
                       "lootTable": loot, "lootSeed": int(tag.get("LootTableSeed", 0)),
                       "items": items}
        except (ValueError, KeyError, TypeError, IndexError, EOFError, struct.error):
            pass
        offset += 3


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("db", type=Path)
    args = parser.parse_args()
    if not args.db.is_dir():
        parser.error("db must be an existing directory")
    for path in sorted(args.db.iterdir()):
        if path.suffix not in (".ldb", ".sst", ".log"):
            continue
        try:
            data = path.read_bytes()
            payloads = table_values(data) if path.suffix in (".ldb", ".sst") else (data,)
            for payload in payloads:
                if not any(term in payload for term in (b"ancient_city", b"suspicious_stew", b"enchanted_book", b"minecraft:potion")):
                    continue
                for record in chest_records(payload):
                    print(json.dumps({"file": path.name, **record}, separators=(",", ":")))
        except (OSError, ValueError, zlib.error, struct.error) as error:
            print(json.dumps({"file": path.name, "error": str(error)}))


if __name__ == "__main__":
    main()
