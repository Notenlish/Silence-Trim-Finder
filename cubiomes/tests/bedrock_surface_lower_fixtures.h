/* Independent NumPy preliminary-height surface lower bounds. */
static const struct { uint64_t seed; int originX,originZ,blended; int expected[16]; } surfaceLowerFixtures[]={
{UINT64_C(0),0,0,0,{96,104,104,104,96,104,104,104,96,104,104,104,96,96,104,104}},
{UINT64_C(1),-16,32,0,{88,88,88,88,88,88,88,88,88,88,88,88,88,88,88,88}},
{UINT64_C(42),-512,-512,1,{120,120,120,120,120,120,120,120,120,120,120,120,120,120,120,120}},
};
