"""Audit the 1.21.90.3 ancient-city pools in the installed executable.

Usage: python tests/bedrock_ancient_city_12190_pool_native_audit.py path/to/Minecraft.Windows.exe
Checks the ordered pool name/weight constants only; it does not execute the PE.
"""
import re
import subprocess
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "160807bf2708d536dc7c9f20e64bed44ca076706de80e834967faa5f7cebc632"
pe = probe.NativePE(Path(sys.argv[1]))
text = subprocess.check_output(["objdump", "-d", "-Mintel",
    "--start-address=0x1469b5e10", "--stop-address=0x1469b82fe", str(pe.path)], text=True)
pending = None
groups = []
current = []
for line in text.splitlines():
    match = re.search(r'lea\s+rdx,\[rip[^]]*\]\s+#\s+0x([0-9a-f]+)', line)
    if match:
        address = int(match.group(1), 16) - pe.base
        try:
            at = pe.offset(address)
            value = pe.data[at:at+100].split(b"\0", 1)[0].decode("ascii")
        except (ValueError, UnicodeDecodeError):
            pending = None
            continue
        if value.startswith("minecraft:ancient_city/"):
            groups.append((value, current))
            current = []
            pending = None
        else:
            pending = value if value.startswith("minecraft:") else None
    match = re.search(r'mov\s+DWORD PTR \[(?:rbp|rsp)[^]]*\],0x([0-9a-f]+)', line)
    if pending and match:
        current.append((pending, int(match.group(1), 16)))
        pending = None

prefix = "minecraft:ancient_city_structures_"
expected = [("minecraft:empty_element", 7)] + [(prefix + name, weight) for name, weight in [
    ("barracks",4), ("chamber_1",4), ("chamber_2",4), ("chamber_3",4),
    ("sauna_1",4), ("small_statue",4), ("large_ruin_1",1), ("tall_ruin_1",1),
    ("tall_ruin_2",1), ("tall_ruin_3",2), ("tall_ruin_4",2),
    ("medium_ruin_1",1), ("medium_ruin_2",1), ("small_ruin_1",1),
    ("small_ruin_2",1), ("large_pillar_1",1), ("medium_pillar_1",1),
    ("ice_box_1",1), ("camp_1",1), ("camp_2",1), ("camp_3",1)]]
assert groups[0] == ("minecraft:ancient_city/city_center", [
    ("minecraft:ancient_city_city_center_city_center_1", 1),
    ("minecraft:ancient_city_city_center_city_center_2", 1),
    ("minecraft:ancient_city_city_center_city_center_3", 1)])
assert groups[1] == ("minecraft:ancient_city/structures", expected)
assert groups[2] == ("minecraft:ancient_city/sculk", [
    ("minecraft:sculk_catalyst_with_patches_city", 6),
    ("minecraft:empty_element", 1)])
assert len(groups) == 7
assert b"minecraft:ancient_city/structures_camp\0" not in pe.data
# The installed executable has no separate structures_camp pool string; camps
# stay in the main structures pool and city-center templates remain the same.
assert b"minecraft:ancient_city/structures_camp\0" not in pe.data
print("1.21.90.3 city pools (same camps-in-main-structures pool) audit passed")
