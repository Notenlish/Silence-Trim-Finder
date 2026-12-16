/* Full-piece FNV-1a fixtures from cubiomes-bedrock b790b76 with the 1.19 native structures-pool correction. */
static const struct { uint64_t seed; int rx,rz; size_t count; uint64_t hash; } cityReferenceFixtures[] = {
    {UINT64_C(1),-5,-5,93,UINT64_C(0xd106db31fb0f348f)},
    {UINT64_C(0),0,0,71,UINT64_C(0x933caa2252476643)},
    {UINT64_C(42),2,-3,86,UINT64_C(0x08fb1f12e2f5e0b4)},
    {UINT64_C(4294967297),7,-4,100,UINT64_C(0x4336fae8b78c3325)},
    {UINT64_C(1234567),-8,3,96,UINT64_C(0x6a28f60abadac1c5)},
};
