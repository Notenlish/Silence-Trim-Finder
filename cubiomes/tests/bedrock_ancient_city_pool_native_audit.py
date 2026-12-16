"""Audit the 1.19.0.5 ancient-city structures pool in the installed executable.

Uses objdump and the pinned PE digest. Checks the ordered name/weight constants
and registration boundary, not the native jigsaw expansion algorithm.
"""
import re
import subprocess
import sys
from pathlib import Path
import bedrock_native_probe as probe

probe.EXPECTED_SHA256 = "7e8a1651a478fc7bd1f3b9ac78921a7ba2e746d2192f09d1e1c1e587989458d5"
pe = probe.NativePE(Path(sys.argv[1]))
text = subprocess.check_output(["objdump", "-d", "-Mintel",
    "--start-address=0x142b7a57f", "--stop-address=0x142b7ab2d", str(pe.path)], text=True)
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
    ("small_ruin_2",1), ("large_pillar_1",1), ("medium_pillar_1",1), ("ice_box_1",1)]]
assert groups == [("minecraft:ancient_city/structures", expected),
    ("minecraft:ancient_city/structures_camp", [(prefix+"camp_1",1),
     (prefix+"camp_2",1), (prefix+"camp_3",1)])], groups

def at(address, expected):
    actual = pe.data[pe.offset(address):pe.offset(address)+len(expected)]
    if actual != expected:
        raise AssertionError(f"instruction changed at RVA {address:#x}")

# Native city-start routine takes its RNG as the third argument, draws the
# rotation with bound 4, loads the city-center pool, then draws a pool index
# from the same RNG using the pool's runtime size.
at(0x31474f0, bytes.fromhex("49 8b f8"))
at(0x3147500, bytes.fromhex("49 8b 00 ba 04 00 00 00 49 8b c8 ff 50 08"))
at(0x3147527, bytes.fromhex("4c 8d 0d da 78 6f 00"))
assert pe.data[pe.offset(0x383ee08):pe.offset(0x383ee08)+35] == b"minecraft:ancient_city/city_center\0"
at(0x314756a, bytes.fromhex("48 8b 07 8b d1 48 8b cf ff 50 08"))
print("1.19.0.5 city pools and start-choice call sites match")
