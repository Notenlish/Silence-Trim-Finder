"""Compare reference jigsaw template dimensions with installed 1.19.0.5 NBT.

This checks dimensions and ordered jigsaw connections, not placement.
Requires nbtlib and an explicit path to data/structures/ancient_city.
"""
import argparse
import re
from pathlib import Path
import nbtlib

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("templates", type=Path)
args = parser.parse_args()
table = (Path(__file__).resolve().parents[1] / "tables/bedrock_ancient_city_jigsaw_1_19_reference.h").read_text()
rows = re.findall(r'\{"([^"]+)",\s*(\d+),\s*(\d+),\s*(\d+),\s*AC_', table)
if not rows:
    raise ValueError("no template records found")
features = {"sculk_catalyst_with_patches_city"}  # feature, not an NBT template
block_text = table.split("static const JigsawBlock g_ancient_city_blocks[] =", 1)[1].split("};", 1)[0]
blocks = re.findall(r'\{(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(\d+),\s*(AJ_\w+),\s*(AC_POOL_\w+|-1),\s*(AJ_\w+)\}', block_text)
templates = re.findall(r'\{"([^"]+)",\s*(\d+),\s*(\d+),\s*(\d+),\s*AC_\w+,\s*(\d+),\s*(\d+)\}', table)
facing = {"down":0, "up":1, "north":2, "south":3, "west":4, "east":5}
pools = {"ancient_city/city_center":"CITY_CENTER", "ancient_city/structures":"STRUCTURES",
         "ancient_city/sculk":"SCULK", "ancient_city/walls":"WALLS",
         "ancient_city/walls/no_corners":"WALLS_NO_CORNERS",
         "ancient_city/city_center/walls":"CITY_CENTER_WALLS",
         "ancient_city/city/entrance":"CITY_ENTRANCE"}
for name, x, y, z in rows:
    if name in features:
        continue
    path = args.templates / (name + ".nbt")
    actual = tuple(map(int, nbtlib.load(path).unpack()["size"]))
    expected = tuple(map(int, (x, y, z)))
    if actual != expected:
        raise ValueError(f"{name}: expected {expected}, installed asset has {actual}")
for name, x, y, z, offset, count in templates:
    if name in features:
        continue
    doc = nbtlib.load(args.templates / (name + ".nbt")).unpack()
    actual = []
    for block in doc["blocks"]:
        nbt = block.get("nbt", {})
        if nbt.get("id") != "minecraft:jigsaw":
            continue
        direction = doc["palette"][block["state"]]["Properties"]["orientation"].split("_")[0]
        pool = nbt["pool"].removeprefix("minecraft:")
        if pool == "empty":
            pool = "-1"
        else:
            pool = "AC_POOL_" + pools[pool]
        actual.append((*map(str, block["pos"]), str(facing[direction]),
            "AJ_" + nbt["name"].removeprefix("minecraft:").upper(), pool,
            "AJ_" + nbt["target"].removeprefix("minecraft:").upper()))
    expected = blocks[int(offset):int(offset)+int(count)]
    if actual != expected:
        raise ValueError(f"{name}: ordered jigsaw records differ: {actual!r} vs {expected!r}")
print(f"checked {len(rows)-len(features)} template dimensions and ordered jigsaw records")
