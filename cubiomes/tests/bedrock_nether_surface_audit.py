"""Read-only pinned Nether surface scalar column anchors; not full game parity."""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe=NativePE(path)
    anchors={
        0x32411f7:'e804f6ffff', # generation -> Nether surface driver
        0x3240a8b:'e8f0e79ffd',0x3240a90:'83e003',0x3240a93:'448d4802',
        0x3240ac5:'4c8904d1', # lower floor writes
        0x3240ad3:'ba05000000',0x3240aed:'ff5008', # roof bounded5
        0x3240af3:'2bc8',0x3240af5:'ffc9', # first roofY=height-draw-1
        0x3240b24:'4c8904d0',0x3240b2b:'75e3',
        0x3240bd4:'e83760e6ff',0x3240be8:'ff5010',
        0x3240c01:'0f8259feffff',0x3240c13:'0f8237feffff',
        0x711276:'488d1d1b9fbb03',0x7112c5:'48890524a97104',
        0x2c827c7:'488d0d22941a02',0x2c827ce:'e87dfc0500',
        0x2c828ec:'488d0d6db37702',0x2ce2562:'488b4078',
        0x2ce2566:'4c8bc8',0x2ce2573:'e828f40600',
        0x304eec3:'f30f5829',0x304eec7:'f30f584904',0x304eedb:'f30f587908',
        0x304eef6:'0f2ec2',0x304eef9:'7412',0x304ef04:'2bd0',
        0x304ef6f:'f30f59f1',0x304ef7b:'f30f59f1',0x304ef7f:'f30f59f0',
        0x304f067:'e8f4070000',0x304f0a3:'f30f59de',0x304f0ab:'f30f589c2498000000',
        0x304f0d6:'f30f5cd3',0x304f0e3:'f30f59c2',0x304f0e7:'f30f58c3',
        0x304f874:'488d35e5bc2201',0x304f947:'f30f58d8',0x304f954:'f30f58d9',
        0x304f96f:'f30f5cd3',0x304f973:'f30f59d5',0x304f977:'f30f58d3',
        0x3224a8e:'418bd8',0x3224aee:'8bd3',0x3224af4:'e8e7a6a1fd',
        0x3224afa:'48c744244010000000',0x3224b42:'e8e9b2e2ff',
        0x3224b52:'48c744244010000000',0x3224b9a:'e891b2e2ff',
        0x3224baa:'48c744244008000000',0x3224bf2:'e839b2e2ff',
        0x3224c31:'448d4704',0x3224c3d:'e87eb1e2ff',0x3224c56:'488938',
        0x304fe12:'e819000000',0x304fec7:'e854eeffff',
        0x304fecc:'4881431018080000',
        0x304ed70:'ff5028',0x304ed87:'ff5028',0x304ed9e:'ff5028',
        0x304edc0:'f30f11442428',0x304edd0:'e81b000000',
        0x304ee2d:'bb00010000',0x304ee68:'ff5008',0x304ee71:'03c6',
        0x304ee73:'ffcb',0x304ee8a:'8987fc030000',
        0x304ff79:'f30f1035cb913b01',0x3050011:'4869d818080000',
        0x3050062:'e849eeffff',0x3050067:'f30f5ec6',
        0x3050072:'f30f59f7',0x3050076:'f3440f58c0',
        0x3224d2f:'e82cb2e2ff',0x3224d5a:'e801b2e2ff',
        0x3224d69:'ff5028',0x3224d78:'f3410f58c0',0x3224d84:'0f97442421',
        0x3224d89:'ff5028',0x3224d98:'f30f58c7',0x3224da3:'0f97442420',
        0x3224da8:'ff5028',0x3224de1:'f30f58c8',0x3224df5:'f30f2cf1',
        0x3224e2a:'440fbf7014',0x3224e7f:'483b08',0x3224e82:'0f840b030000',
        0x3224e98:'483b08',0x3224e9b:'0f85f7020000',
        0x3224ea1:'83faff',0x3224eaa:'85f6',0x3224eac:'7f7f',
        0x3224f32:'8d41fc',0x3224f38:'0f8c67010000',
        0x3224f3e:'8d4101',0x3224f44:'0f8f5b010000',
        0x3224fb8:'807c242000',0x3224fbd:'7469',
        0x3225028:'807c242100',0x322502d:'746e',
        0x32250ad:'7d7c',0x32250ce:'483bd1',0x32250f2:'7537',
        0x3225130:'8bd6',0x3225132:'ffc8',0x3225137:'7c0e',
        0x322515c:'488b88b8020000',0x3225163:'4b894ce500',
        0x322516a:'85d2',0x322516c:'7e2a',0x322516e:'ffca',
        0x322518c:'4b8944e500',0x3225193:'baffffffff',
        0x3225198:'4183ee01',
    }
    for rva,encoded in anchors.items():
        expected=bytes.fromhex(encoded);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Nether surface instruction mismatch {rva:#x}')
    constants={0x4409bc8:0x43800000,0x440914c:0x3f800000,0x4408ee0:0x3f000000,
               0x4409b20:0x42da0000,0x4408d04:0x3e4ccccd,
               0x4408dd0:0x3eaaaaab,0x4408d44:0x3e800000,0x4409798:0x40400000}
    for rva,expected in constants.items():
        if struct.unpack_from('<I',pe.data,pe.offset(rva))[0]!=expected:
            raise ValueError(f'Nether surface constant mismatch {rva:#x}')
    for slot,target in ((0x522ce98,0x3224a60),(0x522cea0,0x3224cc0)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Nether surface vtable mismatch {slot:#x}')
    gradients=((1,1,0),(-1,1,0),(1,-1,0),(-1,-1,0),(1,0,1),(-1,0,1),
               (1,0,-1),(-1,0,-1),(0,1,1),(0,-1,1),(0,1,-1),(0,-1,-1),
               (1,1,0),(0,-1,1),(-1,1,0),(0,-1,-1))
    for i,expected in enumerate(gradients):
        if struct.unpack_from('<fff',pe.data,pe.offset(0x427b560)+12*i)!=expected:
            raise ValueError(f'Legacy gradient mismatch {i}')
    at=pe.offset(0x42cb198)
    if pe.data[at:at+20]!=b'minecraft:soul_sand\0':
        raise ValueError('Soul sand name mismatch')
    print(f'Verified {len(anchors)} Nether surface instruction anchors, {len(constants)} constants and 2 vtable slots.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--exe',required=True)
    audit(parser.parse_args().exe)
