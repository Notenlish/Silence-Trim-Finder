"""Small independent storage vectors for the read-only Data3D probe."""
import struct
from bedrock_ancient_city_biome_record_probe import sample_biome


def main():
    # First two sections are uniform; the third has two-bit indices and a
    # three-entry palette. X/Z/Y=(0,0,5) selects palette entry 2; adjacent
    # Y=4 stays entry 0. No words straddle 32-bit boundaries.
    header = bytes(512) + b"\x01" + struct.pack("<I", 190)
    header += b"\x01" + struct.pack("<I", 190)
    words = bytearray(1024)
    struct.pack_into("<I", words, 0, 2 << 10)
    third = b"\x05" + words + struct.pack("<IIII", 3, 29, 187, 190)
    data = header + third
    assert sample_biome(data, 0, -27, 0) == 190
    assert sample_biome(data, 0, -28, 0) == 29
    assert sample_biome(data, 0, -48, 0) == 190
    try:
        sample_biome(data[:-1], 0, -27, 0)
    except (ValueError, struct.error):
        pass
    else:
        raise AssertionError("truncated palette accepted")
    print("Data3D biome record probe vectors passed")


if __name__ == "__main__":
    main()
