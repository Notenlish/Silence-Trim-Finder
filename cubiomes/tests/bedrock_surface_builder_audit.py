"""Read-only pinned native surface-builder selection anchors.

Checks decoded unsigned priority/first-winner/tie instructions and presence
predicate keys. Component discovery and specialized builder parity are separate.
"""
import argparse
import struct
from bedrock_native_probe import NativePE

def audit(path):
    pe=NativePE(path)
    anchors={
        0x2fb5beb:'33ff',0x2fb5bed:'8bf7', # null winner/zero priority
        0x2fb5c0c:'8bc8', # unsigned32 callback result
        0x2fb5c0e:'483bce',0x2fb5c11:'7603',0x2fb5c13:'488b3b',
        0x2fb5c20:'4883c310', # candidate stride16
        0x2fb5c29:'4885ff', # no tie pass for null winner
        0x2fb5c50:'48393b',0x2fb5c53:'746e', # same identity ignored
        0x2fb5c60:'483bc6',0x2fb5c63:'755e', # only top score ties
        0x325ef29:'e8d2240100', # default component predicate
        0x325f209:'e8122c0100',0x325f213:'83e002', # specialized score2
        0x3271409:'ba77b71bcc', # default requires data-driven surface
        0x3271e30:'ba77b71bcc',0x3271e96:'ba80101cba', # specialized requires BOTH
        0x3262fac:'488d05fd871701', # MesaSurfaceAttributes descriptor name
        0x321e100:'e8bb480300',0x321e108:'e8d3490300',
        0x321e110:'e8eb4a0300',0x321e118:'e8034c0300',
        0x321e120:'e81b4d0300',0x321e128:'e8834e0300', # ordered six
        0x321e18b:'e9404f0300',0x321e19a:'e971500300', # gated Mesa alternatives
        0x3271490:'ba77b71bcc',0x32714f6:'babaf674af', # data AND swamp
        0x3271710:'ba77b71bcc',0x3271776:'baeae1d02b', # data AND frozen ocean
        0x3271989:'ba4251b03e',0x3271b99:'ba3916436e',0x3271c19:'babc35d574',
        0x321e136:'807f7000',0x321e145:'807f6900',
        0x321e155:'e856269dfd',0x321e168:'e873229dfd',
        0x321da80:'e82bf60300',0x321db48:'e8b3f70300', # named asset schemas
        0x325d0e1:'488d0598d9fc01',0x325d331:'488d05d8d7fc01',
        0x32732e0:'e96b9ffeff',0x3273190:'e90ba3feff', # pre-parse thunks
        0x325d28a:'e8a11a0100',0x325d4da:'e851180100', # shared data preparation
        0x325d2b5:'babaf674af',0x325d505:'baeae1d02b', # flag creation keys
        0x325d2df:'e8ccbbb0fd',0x325d52f:'e87cb9b0fd', # flag insertion
        0x326ed55:'ba77b71bcc',0x326ed61:'e84a2affff',0x326ed72:'e8c9b3ffff', # data emplace
        0x3273554:'e8d7b7ffff', # ordinary parameters initialize data
        0x3273071:'e8babcffff',0x327308d:'e8dec3ffff', # Mesa data and attributes
        0x325d8b1:'ba4251b03e',0x325d8db:'e8d0b5b0fd', # Nether flag
        0x325dad1:'babc35d574',0x325dafb:'e8b0b3b0fd', # End flag
        0x3272cb4:'e887ccffff',0x326f965:'ba3916436e', # capped attributes
        0x322584d:'ba29090000',0x3225852:'448d4101',0x3225859:'e832aae2ff', # swamp seed2345/one octave
        0x32258fd:'e89eabe2ff', # float simplex
        0x3225908:'7652', # <=0 skips swamp pass
        0x3225950:'833900',0x3225953:'741e', # materialkind0 terminates search
        0x3225973:'0fbf4f24',0x3225977:'ffc9',0x3225979:'3bc1', # sea-1
        0x322599c:'4b8904cb', # water replacement
        0x32259a0:'73ba', # >=.12 skips upper-state placement
        0x322596e:'e9dd63e7ff', # tail to default
        0x714a66:'488d1d6374bb03', # waterlily name
        0x714ab5:'488905d4887104', # hashed name4e2d390
        0x2c84e2e:'488d0d5b851a02', # constructor hashed name
        0x2c84f2f:'488d0dda8d7702', # handle53fdd10
        0x2c6e1df:'488b052afb7802',0x2c6e1fb:'488b80b8020000',
        0x2c6e202:'48890517237602', # default state53d0520
        0x2ce83d7:'e844db1b00', # waterlily baseconstructor
        0x2ea5f5a:'488b4148',0x2ea5f5e:'4c8bc8', # material slot9 ->r9
        0x2ea5f6a:'e8f1ffecff', # parentconstructor receives material
    }
    for rva,wanted in anchors.items():
        wanted=bytes.fromhex(wanted);at=pe.offset(rva)
        if pe.data[at:at+len(wanted)]!=wanted:raise ValueError(f'Anchor mismatch {rva:#x}')
    value=b'struct MesaSurfaceAttributes>(void) noexcept\0';at=pe.offset(0x43db7b0)
    if pe.data[at:at+len(value)]!=value:raise ValueError('Mesa type name mismatch')
    names={0x43dba80:b'class FlagComponent<struct SwampBiomeSurface>>(void) noexcept',
           0x43dba00:b'class FlagComponent<struct OceanFrozenBiomeSurface>>(void) noexcept',
           0x43db990:b'class FlagComponent<struct NetherBiomeSurface>>(void) noexcept',
           0x43ca550:b'struct CappedSurfaceAttributes>(void) noexcept',
           0x43db920:b'class FlagComponent<struct TheEndBiomeSurface>>(void) noexcept'}
    for rva,name in names.items():
        at=pe.offset(rva)
        if pe.data[at:at+len(name)+1]!=name+b'\0':raise ValueError(f'Name mismatch {rva:#x}')
    for slot,target in ((0x522aa90,0x32732e0),(0x522ab20,0x3273190)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Asset initialization callback mismatch {slot:#x}')
    name=b'minecraft:waterlily\0';at=pe.offset(0x42cbed0)
    if pe.data[at:at+len(name)]!=name:raise ValueError('Waterlily name mismatch')
    print(f'Verified {len(anchors)} surface builder instruction anchors, 6 names and 2 asset hooks.')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',required=True)
    audit(p.parse_args().exe)
