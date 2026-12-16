"""Native-transcribed xoroshiro Perlin constructor, no game execution."""
import struct

MASK = (1 << 64)-1


def rotate(x,n):
    return ((x<<n) | (x>>(64-n))) & MASK


class Stream:
    def __init__(self,a,b):
        self.a,self.b = a,b

    def word(self):
        a,b = self.a,self.b
        result = (rotate((a+b)&MASK,17)+a)&MASK
        b ^= a
        self.a = (rotate(a,49)^b^(b<<21))&MASK
        self.b = rotate(b,28)
        return result

    def bounded(self,n):
        threshold = ((1<<32)-n)%n
        while True:
            product = (self.word()&0xffffffff)*n
            if (product&0xffffffff) >= threshold:
                return product>>32


if __name__ == '__main__':
    print('/* Native-transcribed explicit-stream constructor vectors. */')
    print('static const PerlinInitFixture perlinInitFixtures[] = {')
    states = [(1,2),(0,MASK),(MASK,0),(MASK,MASK),
              (0x9e3779b97f4a7c15,0x6a09e667f3bcc909),
              (0x123456789abcdef0,0xfedcba9876543210),(0,1),(1,0)]
    for a,b in states:
        rng=Stream(a,b)
        offsets=[struct.unpack('<I',struct.pack('<f',(rng.word()>>11)*2.0**-45))[0] for _ in range(3)]
        perm=list(range(256))
        for i in range(256):
            j=i+rng.bounded(256-i)
            perm[i],perm[j]=perm[j],perm[i]
        pairs=','.join(f'UINT64_C(0x{x:016x})' for x in [a,b,rng.a,rng.b])
        off=','.join(f'0x{x:08x}U' for x in offsets)
        print(f'{{{{{pairs}}},{{{off}}},{{'+','.join(map(str,perm))+'}},')
    print('};')
