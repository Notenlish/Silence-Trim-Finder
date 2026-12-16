"""Compare complete layouts against a separately built corrected reference.

Usage: python this_script.py <cubiomes.dll> <reference-probe.exe>
The probe must be built as documented in bedrock_ancient_city_reference_probe.c.
This compares implementations; it is not an independent game observation.
"""
import ctypes
import random
import subprocess
import sys
from pathlib import Path


class Pos(ctypes.Structure):
    _fields_ = [("x", ctypes.c_int), ("z", ctypes.c_int)]


class Pos3(ctypes.Structure):
    _fields_ = [(axis, ctypes.c_int) for axis in "xyz"]


class Start(ctypes.Structure):
    _fields_ = [("candidate", Pos), ("rotation", ctypes.c_int),
                ("center", ctypes.c_int)]


class Piece(ctypes.Structure):
    _fields_ = [("name", ctypes.c_char_p), ("origin", Pos3),
                ("minimum", Pos3), ("maximum", Pos3),
                ("rotation", ctypes.c_int), ("depth", ctypes.c_int)]


library = ctypes.CDLL(str(Path(sys.argv[1]).resolve()))
start = library.getBedrockAncientCityStartModel
start.argtypes = [ctypes.c_int, ctypes.c_uint64, ctypes.c_int, ctypes.c_int,
                  ctypes.POINTER(Start)]
pieces = library.getBedrockAncientCityPiecesModel
pieces.argtypes = [ctypes.c_int, ctypes.c_uint64, ctypes.c_int, ctypes.c_int,
                   ctypes.POINTER(Piece), ctypes.c_size_t,
                   ctypes.POINTER(ctypes.c_size_t)]
probe = str(Path(sys.argv[2]).resolve())
randomizer = random.Random(0x1190AC)
for case in range(128):
    seed = randomizer.getrandbits(64)
    rx, rz = (randomizer.randint(-20000, 20000) for _ in range(2))
    candidate = Start()
    assert start(11900, seed, rx, rz, ctypes.byref(candidate)) == 0
    result, count = (Piece * 512)(), ctypes.c_size_t()
    assert pieces(11900, seed, rx, rz, result, 512, ctypes.byref(count)) == 0
    lines = subprocess.check_output(
        [probe, str(seed), str(candidate.candidate.x // 16),
         str(candidate.candidate.z // 16)], text=True).splitlines()
    assert int(lines[0]) == count.value == len(lines) - 1, (case, seed, rx, rz)
    for i, line in enumerate(lines[1:]):
        p = result[i]
        actual = (p.name.decode("ascii"), p.origin.x, p.origin.y, p.origin.z,
                  p.minimum.x, p.minimum.y, p.minimum.z,
                  p.maximum.x, p.maximum.y, p.maximum.z, p.rotation, p.depth)
        fields = line.split()
        expected = (fields[0], *(int(v) for v in fields[1:]))
        if actual != expected:
            raise AssertionError((case, seed, rx, rz, i, actual, expected))
print("128 full ancient-city layouts match the corrected reference")
