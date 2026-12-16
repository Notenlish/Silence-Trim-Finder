"""Generate reference fixtures using the separately compiled reference probe."""
import argparse
import subprocess
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("probe", type=Path)
parser.add_argument("output", type=Path)
args = parser.parse_args()
cases = [(1,-5,-5,-110,-115), (0,0,0,12,6), (42,2,-3,57,-59),
         (4294967297,7,-4,176,-87), (1234567,-8,3,-186,78)]
out = ["/* Full-piece FNV-1a fixtures from cubiomes-bedrock b790b76 with the 1.19 native structures-pool correction. */",
       "static const struct { uint64_t seed; int rx,rz; size_t count; uint64_t hash; } cityReferenceFixtures[] = {"]
for seed, rx, rz, cx, cz in cases:
    lines = subprocess.check_output([str(args.probe), str(seed), str(cx), str(cz)], text=True).splitlines()
    count = int(lines[0])
    if count != len(lines)-1:
        raise ValueError("reference probe returned inconsistent piece count")
    h = 14695981039346656037
    for line in lines[1:]:
        fields = line.split()
        data = fields[0].encode("ascii") + b"\0" + b"".join(
            (int(value) & 0xffffffff).to_bytes(4, "little") for value in fields[1:])
        for value in data:
            h = ((h ^ value) * 1099511628211) & 0xffffffffffffffff
    out.append("    {UINT64_C(%d),%d,%d,%d,UINT64_C(0x%016x)}," % (seed,rx,rz,count,h))
out.append("};\n")
args.output.write_text("\n".join(out), encoding="ascii")
