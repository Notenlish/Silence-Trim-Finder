"""Native-derived population seeding diagnostic, NOT a world-to-chest predictor.

Run with Python + NumPy. No game files or TEMP probes are needed. Word offsets
are searched against captured saved seeds; they are not predicted draw counts.
The getter's low-word use is traced. Earlier structure consumption, actual
placed-chest counts and loader marker insertion order need verification.
Default traces use explicitly supplied counts
and marker orders; they do not infer them from a world.
"""
import argparse
import json

import numpy as np


def population_seed(low_seed, x, z):
    words = np.random.RandomState(low_seed & 0xffffffff).randint(
        0, 2**32, size=2, dtype=np.uint32)
    a, b = ((int(word) >> 1) | 1 for word in words)
    return ((x * a + z * b) ^ low_seed) & 0xffffffff


def inspect(low_seed, x, z, targets, count):
    seed = population_seed(low_seed, x, z)
    words = np.random.RandomState(seed).randint(
        0, 2**32, size=count, dtype=np.uint32)
    return {
        "world_seed_low32": low_seed & 0xffffffff,
        "chunk": [x, z],
        "population_seed": seed,
        "rotation_if_stream_starts_at_selection": int(words[0]) % 4,
        "sunken_native_index_if_stream_starts_at_selection": int(words[1]) % 20,
        "saved_seed_matches_zero_based": {
            str(target): np.flatnonzero((words >> 1) == target).tolist()
            for target in targets
        },
    }


def trace_stages(seed, chest_count, marker_order, entry_offset=0):
    """Independent conditional trace; order is input, never asset-order proof."""
    rng = np.random.RandomState(seed)
    rng.randint(0, 2**32, size=entry_offset, dtype=np.uint32)
    draws = []

    def draw(stage, bound=None):
        raw = int(rng.randint(0, 2**32, dtype=np.uint32))
        value = raw % bound if bound else raw >> 1
        draws.append({"word": entry_offset + len(draws), "stage": stage, "value": value})
        return value

    draw("rotation", 4)
    draw("sunken template", 20)
    draw("wood settings", 9)
    for _ in range(chest_count):
        draw("provisional chest seed")
    saved = {}
    for marker in marker_order:
        if marker != "map" and draw(marker + " gate", 10) < 5:
            continue
        saved[marker] = draw(marker + " saved seed")
    return {"caller_supplied_entry_offset": entry_offset,
            "caller_supplied_marker_order": marker_order,
            "caller_supplied_seedless_placed_chests": chest_count,
            "draws": draws, "saved_seeds": saved}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--low-seed", type=int, default=1)
    parser.add_argument("--chunk", type=int, nargs=2)
    parser.add_argument("--target", type=int, action="append")
    parser.add_argument("--words", type=int, default=16384)
    args = parser.parse_args()
    if args.words < 2:
        parser.error("--words must be at least two")
    if args.chunk:
        print(json.dumps(inspect(args.low_seed, *args.chunk,
                                 args.target or [], args.words), indent=2))
        return
    for x, z, targets, expected_seed, offsets, conditions in [
        (-12, -9, [1031213336], 45253374, [7], (3, ["supply", "map", "treasure"])),
        (-46, 24, [665211772, 1545921123], 1609374607, [5, 7], (2, ["map", "treasure"])),
        (-158, 89, [1152557260, 554390494], 1846776050, [3066, 2948], (1, ["supply"], 3061)),
    ]:
        result = inspect(1, x, z, targets, max(args.words, max(offsets) + 1))
        assert result["population_seed"] == expected_seed
        for target, offset in zip(targets, offsets):
            assert offset in result["saved_seed_matches_zero_based"][str(target)]
        if conditions:
            trace = trace_stages(expected_seed, *conditions)
            assert targets[0] in trace["saved_seeds"].values()
            if "treasure" in trace["saved_seeds"]:
                assert trace["saved_seeds"]["treasure"] == targets[1]
            result["conditional_template_trace"] = trace
            if x == -158:
                result["earlier_game_checkpoint"] = {
                    "table": "stronghold_corridor", "pos": [-2513, -5, 1436],
                    "saved_seed": 554390494, "word": 2948,
                    "unexplained_words_after_checkpoint": 112,
                }
                result["unresolved"] = "3061 words before selection remain unmodeled; stronghold chest seed matches at 2948."
        else:
            result["unresolved"] = "Supply seed at word 3066; earlier consumption is unexplained."
        print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
