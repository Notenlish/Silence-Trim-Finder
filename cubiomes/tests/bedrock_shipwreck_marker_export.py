"""Generate native-derived marker-order model checks, NOT game observations.

The native hash is FNV-1a on each little-endian coordinate followed by hash
combining. For at most three distinct markers there is no rehash: bucket groups
retain first-appearance order, and each group traverses in reverse insertion
order. This exporter groups markers rather than reproducing the C insertion
implementation. Uses only Python's standard library; no game files are needed.
"""
import argparse
from pathlib import Path
import random

MASK64 = (1 << 64) - 1


def coordinate_hash(value):
    result = 0xcbf29ce484222325
    for byte in (value & 0xffffffff).to_bytes(4, "little"):
        result = ((result ^ byte) * 0x100000001b3) & MASK64
    return result


def position_hash(point):
    value = 0
    for coordinate in point:
        value ^= (coordinate_hash(coordinate) + 0x9e3779b9
                  + (value << 6) + (value >> 2)) & MASK64
    return value


def order_markers(points):
    groups = {}
    for index, point in enumerate(points):
        groups.setdefault(position_hash(point) % 8, []).append(index)
    return [index for group in groups.values() for index in reversed(group)]


def export():
    cases = [[], [(-181, 40, -137), (-180, 40, -146), (-179, 37, -153)],
             [(-727, 49, 389), (-733, 51, 390)],
             [(-2147483648, 2147483647, 0), (2147483647, -2147483648, -1)]]
    # Deliberately include all pair/triple bucket patterns, beyond random cases.
    bucket_points = [[] for _ in range(8)]
    for x in range(128):
        point = (x, 0, -17)
        bucket_points[position_hash(point) % 8].append(point)
    for a in range(8):
        for b in range(8):
            for c in range(8):
                used = [0] * 8
                points = []
                for bucket in (a, b, c):
                    points.append(bucket_points[bucket][used[bucket]])
                    used[bucket] += 1
                cases.append(points)
    rng = random.Random(11830)
    for count in range(1, 4):
        for _ in range(64):
            cases.append([tuple(rng.randrange(-(1 << 31), 1 << 31)
                                for _ in range(3)) for _ in range(count)])
    lines = ["/* Native-derived explicit-insertion model fixtures; NOT game data. */",
             "static const struct { int count; Pos3 markers[3]; int order[3]; } shipwreckMarkerFixtures[] = {"]
    for points in cases:
        order = order_markers(points)
        vectors = ["{%d,%d,%d}" % p for p in points] or ["{0,0,0}"]
        indices = ",".join(map(str, order)) or "0"
        lines.append("{%d,{%s},{%s}}," % (len(points), ",".join(vectors), indices))
    lines.append("};\n")
    return "\n".join(lines)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    args.output.write_text(export(), encoding="ascii")
