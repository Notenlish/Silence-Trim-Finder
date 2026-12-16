"""NumPy vectors for native cold eligibility; acceptance is synthetic, not game evidence."""
import math
import numpy as np


def vector(seed, policy):
    f = np.float32
    rng = np.random.RandomState(seed & 0xffffffff)
    words = rng.randint(0, 2**32, 2, dtype=np.uint32)
    angle = f(f(int(words[0]) / 2**32) * f(2 * math.pi))
    distance = 40 + int(words[1]) % 16
    cache, chunks = {}, []
    queries = calls = 0
    trace = 14695981039346656037
    for attempt in range(1000):
        scaled = f(angle * f(10430.3779296875))
        ci, si = int(f(scaled + f(16384))) & 65535, int(scaled) & 65535
        # Table initializer's input multiplication rounds BEFORE sinf.
        cosine = f(np.sin(f(f(ci) * f(2 * math.pi / 65536))))
        sine = f(np.sin(f(f(si) * f(2 * math.pi / 65536))))
        x, z = math.floor(f(f(distance) * cosine)), math.floor(f(f(distance) * sine))
        candidates = []
        for rx in range((x-8)//34, (x+7)//34 + 1):
            for rz in range((z-8)//34, (z+7)//34 + 1):
                if (rx, rz) not in cache:
                    rs = (seed + rx*341873128712 + rz*132897987541 + 10387312) & 0xffffffff
                    w = np.random.RandomState(rs).randint(0, 2**32, 4, dtype=np.uint32)
                    cache[rx, rz] = (rx*34 + (int(w[0])%26+int(w[1])%26)//2,
                                     rz*34 + (int(w[2])%26+int(w[3])%26)//2)
                cx, cz = cache[rx, rz]
                if x-8 <= cx < x+8 and z-8 <= cz < z+8:
                    candidates.append((cx, cz))
        placed = False
        for cx, cz in sorted(candidates):
            calls += 1
            for v in (cx, cz):
                trace = ((trace ^ (v & 0xffffffff)) * 1099511628211) & (2**64-1)
            accepted = (policy == 0 or (policy == 2 and calls > 7)
                        or (policy == 3 and (cx+cz)%3 == 0)
                        or (policy in (6, 7) and calls <= policy-5))
            if accepted:
                chunks.append((cx, cz))
                queries += (cx-(x-8))*16 + (cz-(z-8)) + 1
                last = (cx, cz)
                placed = True
                break
        if not placed:
            queries += 256
            last = (x+7, z+7)
        angle = f(angle + f(1.8849557638168335 if placed else 0.7853981852531433))
        distance += 8 if placed else 4
        if len(chunks) == 3:
            break
    rx, rz = last[0]//34, last[1]//34
    rs = (seed + rx*341873128712 + rz*132897987541 + 10387312) & 0xffffffff
    w = np.random.RandomState(rs).randint(0, 2**32, 5, dtype=np.uint32)
    chunks += [(0, 0)] * (3-len(chunks))
    pos = ','.join('{%d,%d}' % c for c in chunks)
    return f'{{UINT64_C({seed}),{policy},{{{pos}}},{{{last[0]},{last[1]}}},{attempt+1},{queries},{calls},UINT64_C({trace}),{int(w[4])}U}}'


if __name__ == '__main__':
    print('/* Independent NumPy/native-schedule vectors, synthetic acceptance. */')
    print('static const EligibilityFixture eligibilityFixtures[] = {')
    for seed in (0, 1, 42, 0xffffffff, 4294967297):
        for policy in (0, 1, 2, 3, 6, 7):
            print(vector(seed, policy) + ',')
    print('};')
