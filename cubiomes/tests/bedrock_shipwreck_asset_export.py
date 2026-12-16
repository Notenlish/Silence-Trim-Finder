"""Extract dimensions/chest facts from external 1.18.30 shipwreck NBT assets.

Requires nbtlib for regeneration only; the C library and tests do not.
Raw structure blocks and game assets are not copied into the repository.
"""
import argparse
import hashlib
import itertools
from pathlib import Path

import nbtlib

SHAPES = ["withmast", "upsidedownfull", "upsidedownfronthalf", "upsidedownbackhalf",
          "sidewaysfull", "sidewaysfronthalf", "sidewaysbackhalf", "rightsideupfull",
          "rightsideupfronthalf", "rightsideupbackhalf"]
LOOT = {"mapChest": 0, "supplyChest": 1, "treasureChest": 2}


def transform(pos, origin, rotation):
    x, y, z = pos
    x, z = [(x, z), (-z, x), (-x, -z), (z, -x)][rotation]
    return x + origin[0], y + origin[1], z + origin[2]


def vector(pos):
    return "{%d,%d,%d}" % tuple(pos)


def export(templates):
    catalog = ["/* Generated 1.18.30 asset metadata only. See docs/bedrock-shipwreck-loot.md. */",
               "static const BedrockShipwreckTemplate shipwreckTemplates[] = {"]
    fixtures = ["/* Independent asset-coordinate transforms; NOT world-placement fixtures. */",
                "static const struct { int id,rotation; Pos3 origin,min,max; int count; BedrockShipwreckChest chests[3]; } shipwreckLayoutFixtures[] = {"]
    for shape_index, shape in enumerate(SHAPES):
        for degraded in range(2):
            name = "sw" + shape + ("degraded" if degraded else "")
            path = templates / (name + ".nbt")
            document = nbtlib.load(path).unpack()
            size = tuple(map(int, document["size"]))
            chest_blocks = {tuple(b["pos"]) for b in document["blocks"]
                            if b.get("nbt", {}).get("id") == "minecraft:chest"}
            for block in document["blocks"]:
                nbt = block.get("nbt", {})
                if nbt.get("id") == "minecraft:chest" and "LootTableSeed" in nbt:
                    raise ValueError(f"{path.name}: expected a seedless template chest")
            chests = []
            for block in document["blocks"]:
                marker = block.get("nbt", {}).get("metadata")
                if marker is None:
                    continue
                loot = LOOT[marker]
                x, y, z = map(int, block["pos"])
                pos = (x, y - 1, z)
                if pos not in chest_blocks:
                    raise ValueError(f"{path.name}: marker has no chest immediately below")
                chests.append((pos, loot))
            if not 1 <= len(chests) <= 3 or len(chests) != len(chest_blocks):
                raise ValueError(f"{path.name}: chest/marker coverage mismatch")
            digest = hashlib.sha256(path.read_bytes()).hexdigest()
            catalog.append(f"/* {path.name}: SHA256 {digest} */")
            local_chests = ",".join("{%s,%d}" % (vector(p), kind) for p, kind in chests)
            catalog.append('{"shipwreck/%s",%d,%d,%d,%d,{%s}},' %
                           (name, *size, len(chests), local_chests))
            template_id = shape_index * 2 + degraded
            for origin in [(0, 0, 0), (128, 40, -256), (-104, 64, 208)]:
                corners = list(itertools.product(*[(0, axis - 1) for axis in size]))
                for rotation in range(4):
                    transformed = [transform(p, origin, rotation) for p in corners]
                    minimum = tuple(min(p[axis] for p in transformed) for axis in range(3))
                    maximum = tuple(max(p[axis] for p in transformed) for axis in range(3))
                    placed = ",".join("{%s,%d}" % (vector(transform(p, origin, rotation)), kind)
                                      for p, kind in chests)
                    fixtures.append("{%d,%d,%s,%s,%s,%d,{%s}}," % (
                        template_id, rotation, vector(origin), vector(minimum), vector(maximum),
                        len(chests), placed))
    catalog.append("};\n")
    fixtures.append("};\n")
    return "\n".join(catalog), "\n".join(fixtures)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--templates", required=True, type=Path)
    parser.add_argument("--catalog", required=True, type=Path)
    parser.add_argument("--fixtures", required=True, type=Path)
    args = parser.parse_args()
    catalog, fixtures = export(args.templates)
    args.catalog.write_text(catalog, encoding="ascii")
    args.fixtures.write_text(fixtures, encoding="ascii")
