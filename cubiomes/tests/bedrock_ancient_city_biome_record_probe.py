"""Read one raw 1.19 overworld Data3D biome sample from SST records.

Usage: python tests/bedrock_ancient_city_biome_record_probe.py DB X Y Z
The scan does not read the WAL or manifest and is not a LevelDB snapshot.
It may report stale, deleted or incomplete data. This probe assumes the
default 1.19 overworld's minimum Y=-64 and stored numeric biome IDs.
Storage references: https://unmined.net/2021/12/10/dev-bedrock-1-18-3d-biome-format/
and https://team-lodestone.github.io/Documentation/Bedrock/LevelDB_Output_Array_Formats/Data3D_Format
"""
import argparse
import json
import struct
from pathlib import Path

from bedrock_ancient_city_overlap_probe import table_entries


def sample_biome(data, x, y, z):
    if not -64 <= y < 320 or len(data) < 512:
        raise ValueError("unsupported height or truncated heightmap")
    target = (y + 64) // 16
    index = (x % 16) * 256 + (z % 16) * 16 + y % 16
    offset = 512
    previous = None
    for layer in range(target + 1):
        header = data[offset]
        offset += 1
        bits = header >> 1
        if bits == 127:
            if previous is None:
                raise ValueError("repeated first biome section")
            section = previous
        elif bits == 0:
            biome = struct.unpack_from("<I", data, offset)[0]
            offset += 4
            section = (0, b"", (biome,))
        elif bits in (1, 2, 3, 4, 5, 6, 8, 16):
            per_word = 32 // bits
            length = 4 * ((4096 + per_word - 1) // per_word)
            words = data[offset:offset + length]
            if len(words) != length:
                raise ValueError("truncated biome indices")
            offset += length
            size = struct.unpack_from("<I", data, offset)[0]
            offset += 4
            if not 1 <= size <= 4096:
                raise ValueError("invalid biome palette size")
            palette = struct.unpack_from(f"<{size}I", data, offset)
            offset += 4 * size
            section = (bits, words, palette)
        else:
            raise ValueError("unsupported biome index width")
        previous = section
    bits, words, palette = section
    if not bits:
        return palette[0]
    per_word = 32 // bits
    word = struct.unpack_from("<I", words, 4 * (index // per_word))[0]
    entry = (word >> ((index % per_word) * bits)) & ((1 << bits) - 1)
    if entry >= len(palette):
        raise ValueError("biome palette index out of bounds")
    return palette[entry]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("db", type=Path)
    parser.add_argument("x", type=int)
    parser.add_argument("y", type=int)
    parser.add_argument("z", type=int)
    args = parser.parse_args()
    if not args.db.is_dir():
        parser.error("db must be an existing directory")
    chunk = (args.x // 16, args.z // 16)
    records = []
    for path in sorted(args.db.iterdir()):
        if path.suffix not in (".ldb", ".sst"):
            continue
        try:
            for key, value in table_entries(path.read_bytes()):
                if len(key) != 17 or key[8] != 0x2b or struct.unpack_from("<ii", key) != chunk:
                    continue
                trailer = struct.unpack_from("<Q", key, 9)[0]
                if trailer & 255 == 1:
                    records.append({"file": path.name, "sequence": trailer >> 8,
                                    "biome_id": sample_biome(value, args.x, args.y, args.z)})
        except (OSError, ValueError, IndexError, struct.error) as error:
            print(json.dumps({"file": path.name, "error": str(error)}))
    print(json.dumps({"position": [args.x, args.y, args.z], "records": records}))


if __name__ == "__main__":
    main()
