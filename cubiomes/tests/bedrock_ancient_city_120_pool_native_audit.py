"""Audit the 1.20.0.1 ancient-city pools in the installed executable.

Usage: python tests/bedrock_ancient_city_120_pool_native_audit.py path/to/Minecraft.Windows.exe
Checks the ordered pool name/weight constants only; it does not execute the PE.
"""
import re
import subprocess
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "fefd76c27defadc9ed269bf8ce3509ea4dfaed6d7049f74b3f83e8065a566789"
pe = probe.NativePE(Path(sys.argv[1]))
text = subprocess.check_output(["objdump", "-d", "-Mintel",
    "--start-address=0x14161d2c0", "--stop-address=0x14161e646", str(pe.path)], text=True)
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
# The start routine loads the city-center pool name and draws a bounded-four
# rotation from its supplied RNG before selecting a pool index.
assert pe.data[pe.offset(0x34dedce):pe.offset(0x34dedce)+7] == bytes.fromhex('4c 8d 0d 5b 12 01 01')
assert 0x34dedce + 7 + 0x101125b == 0x44f0030
at = lambda address, expected: pe.data[pe.offset(address):pe.offset(address)+len(expected)]
assert at(0x34deda3, bytes.fromhex('ba 04 00 00 00 49 8b c8 48 8b 40 08')) == \
    bytes.fromhex('ba 04 00 00 00 49 8b c8 48 8b 40 08')
assert at(0x34dedd8, bytes.fromhex('41 8d 55 22')) == bytes.fromhex('41 8d 55 22')
print("1.20.0.1 city pools (camps in main structures pool) and start-choice audit passed")
