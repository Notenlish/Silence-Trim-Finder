"""Export factual expectations from external Bedrock 1.18.30 shipwreck assets.

python tests/bedrock_loot_asset_export.py --tables <vanilla loot_tables/chests>
    --supply-tables <vanilla_1.17.0 loot_tables/chests> --output <fixture.h>
For the historical flattened template pack, omit --supply-tables.
No game asset or source implementation is bundled by this exporter.
"""
import argparse
import hashlib
import json
from pathlib import Path


def bounds(value):
    return (value["min"], value["max"]) if isinstance(value, dict) else (value, value)


def export(tables, supply_tables):
    names = ["shipwreck.json", "shipwrecksupply.json", "shipwrecktreasure.json"]
    pools, entries, provenance = [], [], []
    flags = {"set_count": 1, "set_data": 2, "random_aux_value": 4,
             "enchant_randomly": 8, "exploration_map": 16}
    for table_type, name in enumerate(names):
        source = (supply_tables if table_type == 1 else tables) / name
        raw = source.read_bytes()
        provenance.append(f" * {name}: SHA256 {hashlib.sha256(raw).hexdigest()}")
        document = json.loads(raw)
        for p, pool in enumerate(document["pools"]):
            roll_min, roll_max = bounds(pool["rolls"])
            total = sum(entry.get("weight", 1) for entry in pool["entries"])
            pools.append(f"{{{table_type},{p},{roll_min},{roll_max},{total},{len(pool['entries'])}}},")
            for e, entry in enumerate(pool["entries"]):
                if entry["type"] != "item":
                    raise ValueError("Only the original shipwreck item entries are supported")
                count_min = count_max = 1
                data_min = data_max = function_flags = 0
                destination = "NULL"
                for function in entry.get("functions", []):
                    kind = function["function"]
                    function_flags |= flags[kind]  # Unknown functions fail closed.
                    if kind == "set_count":
                        count_min, count_max = bounds(function["count"])
                    elif kind == "set_data":
                        data_min, data_max = bounds(function["data"])
                    elif kind == "random_aux_value":
                        data_min, data_max = bounds(function["values"])
                    elif kind == "exploration_map":
                        destination = json.dumps(function["destination"])
                entries.append("{%d,%d,%d,%s,%d,%d,%d,%d,%d,%d,%s}," % (
                    table_type, p, e, json.dumps(entry["name"]), entry.get("weight", 1),
                    count_min, count_max, data_min, data_max, function_flags, destination))
    return "\n".join([
        "/* External 1.18.30 asset metadata, not game loot-generation fixtures.",
        *provenance, " */",
        "static const struct { int type,pool,min,max,weight,entries; } lootPoolFixtures[] = {",
        *pools, "};",
        "static const struct { int type,pool,entry; const char *item; int weight,minCount,maxCount,minData,maxData; uint32_t functions; const char *destination; } lootEntryFixtures[] = {",
        *entries, "};", ""])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tables", required=True, type=Path)
    parser.add_argument("--supply-tables", type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    args.output.write_text(export(args.tables, args.supply_tables or args.tables), encoding="ascii")
