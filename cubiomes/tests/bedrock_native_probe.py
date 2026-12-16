"""Read-only inspection of the externally installed, pinned 1.18.30.4 PE.

No native code is executed. Byte-pattern xrefs are candidates, not decoded
instruction proofs; inspect their containing function with objdump. All command
addresses are RVAs. No binary bytes are copied into project outputs.
Function ranges join contiguous explicitly chained x64 unwind fragments.
Noncontiguous cold ranges remain separate; leaf functions may lack unwind data.
"""
import argparse
import bisect
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess

EXPECTED_SHA256 = "de504724c982a218332b9201b235171a80b58ce263ed0cc91483c72f72a1ab42"


class NativePE:
    def __init__(self, path):
        self.path = Path(path)
        self.data = self.path.read_bytes()
        if hashlib.sha256(self.data).hexdigest() != EXPECTED_SHA256:
            raise ValueError("Executable does not match the pinned 1.18.30.4 SHA256")
        pe = struct.unpack_from("<I", self.data, 0x3c)[0]
        count = struct.unpack_from("<H", self.data, pe + 6)[0]
        optional_size = struct.unpack_from("<H", self.data, pe + 20)[0]
        self.base = struct.unpack_from("<Q", self.data, pe + 24 + 24)[0]
        self.sections = []
        for i in range(count):
            at = pe + 24 + optional_size + 40 * i
            name = self.data[at:at + 8].split(b"\0")[0].decode()
            virtual_size, rva, size, raw = struct.unpack_from("<IIII", self.data, at + 8)
            self.sections.append((name, rva, virtual_size, raw, size))
        entries = []
        _, _, _, raw, size = next(s for s in self.sections if s[0] == ".pdata")
        for at in range(raw, raw + size - 11, 12):
            start, end, unwind = struct.unpack_from("<III", self.data, at)
            if start:
                entries.append((start, end, unwind))
        self.functions = self.unwind_ranges(entries)
        self.starts = [f[0] for f in self.functions]

    def unwind_ranges(self, entries):
        roots = {}

        def root(entry, visiting):
            if entry in roots:
                return roots[entry]
            if entry in visiting or len(visiting) >= 32:
                raise ValueError("Invalid/cyclic x64 unwind chain")
            at = self.offset(entry[2])
            flags = self.data[at] >> 3
            if flags & 4:  # UNW_FLAG_CHAININFO, after aligned UNWIND_CODE slots
                count = self.data[at + 2]
                parent_at = at + 4 + 2 * ((count + 1) & ~1)
                parent = struct.unpack_from("<III", self.data, parent_at)
                owner = root(parent, visiting | {entry})
            else:
                owner = entry  # shared unwind bytes alone do NOT imply one function
            roots[entry] = owner
            return owner

        groups = {}
        for entry in entries:
            groups.setdefault(root(entry, set()), []).append(entry[:2])
        ranges = []
        for group in groups.values():
            merged = []
            for start, end in sorted(group):
                if merged and start <= merged[-1][1]:
                    merged[-1] = (merged[-1][0], max(end, merged[-1][1]))
                else:
                    merged.append((start, end))
            ranges.extend(merged)
        return sorted(ranges)

    def offset(self, rva):
        for _, start, _, raw, size in self.sections:
            if start <= rva < start + size:
                return raw + rva - start
        raise ValueError(f"Unmapped RVA {rva:#x}")

    def rva(self, offset):
        for _, start, _, raw, size in self.sections:
            if raw <= offset < raw + size:
                return start + offset - raw
        raise ValueError(f"Unmapped file offset {offset:#x}")

    def function(self, rva):
        index = bisect.bisect_right(self.starts, rva) - 1
        if index >= 0:
            start, end = self.functions[index]
            if start <= rva < end:
                return start, end
        raise ValueError(f"No unwind function contains {rva:#x}")

    def xrefs(self, target, calls=False):
        _, start, _, raw, size = next(s for s in self.sections if s[0] == ".text")
        code = self.data[raw:raw + size]
        pattern = (rb"\xe8(....)" if calls else
                   rb"[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d](....)")
        length = 5 if calls else 7
        # Candidates can start inside a previous candidate's displacement.
        # Non-overlapping regex iteration can hide real instruction xrefs.
        for match in re.finditer(b"(?=" + pattern + b")", code, re.S):
            rva = start + match.start()
            if rva + length + struct.unpack("<i", match[1])[0] == target:
                yield rva


def number(value):
    return int(value, 0)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", required=True, type=Path)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--calls", type=number)
    group.add_argument("--rip", type=number)
    group.add_argument("--pointers", type=number)
    group.add_argument("--pointer-refs", type=number)
    group.add_argument("--function", type=number)
    parser.add_argument("--count", type=int, default=8)
    parser.add_argument("--objdump", type=Path)
    args = parser.parse_args()
    pe = NativePE(args.exe)
    if args.function is not None:
        start, end = pe.function(args.function)
        if args.objdump:
            subprocess.run([str(args.objdump), "-d", "-Mintel",
                            f"--start-address={pe.base + start:#x}",
                            f"--stop-address={pe.base + end:#x}", str(args.exe)], check=True)
        else:
            print(json.dumps({"start": hex(start), "end": hex(end)}))
    elif args.pointers is not None:
        if not 1 <= args.count <= 1024:
            parser.error("--count must be in 1..1024")
        at = pe.offset(args.pointers)
        for i in range(args.count):
            value = struct.unpack_from("<Q", pe.data, at + 8 * i)[0]
            print(hex(args.pointers + 8 * i), hex(value - pe.base))
    elif args.pointer_refs is not None:
        value = struct.pack("<Q", pe.base + args.pointer_refs)
        for match in re.finditer(re.escape(value), pe.data):
            print(hex(pe.rva(match.start())))
    else:
        target = args.calls if args.calls is not None else args.rip
        for rva in pe.xrefs(target, args.calls is not None):
            try:
                start, end = pe.function(rva)
                print(hex(rva), hex(start), hex(end))
            except ValueError:
                print(hex(rva), "no containing unwind function")


if __name__ == "__main__":
    main()
