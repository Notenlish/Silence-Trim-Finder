"""Pinned static Mesa setup evidence; does not execute native client code."""
import argparse
import struct
from bedrock_native_probe import NativePE


def imported_symbol(pe,slot):
    header=struct.unpack_from('<I',pe.data,0x3c)[0]
    directory,size=struct.unpack_from('<II',pe.data,header+24+112+8)
    at=pe.offset(directory)
    for descriptor in range(at,at+size-19,20):
        original,_,_,_,first=struct.unpack_from('<5I',pe.data,descriptor)
        if not first:break
        if slot<first or (slot-first)%8:continue
        index=(slot-first)//8
        for i in range(index+1):
            entry=struct.unpack_from('<Q',pe.data,pe.offset(original)+8*i)[0]
            if not entry:break
        else:
            if entry>>63:raise ValueError('Unexpected ordinal import')
            name=pe.offset(entry)+2
            return pe.data[name:pe.data.index(b'\0',name)].decode('ascii')
    raise ValueError('Import slot outside descriptor thunk tables')


def audit(path):
    pe=NativePE(path)
    anchors={
        # Modern Mesa skips both scans when height-1 is below the lower bound,
        # after the thickness draw; equal bounds still scan the last block.
        0x3223ce5:'8d70ff',0x3223ce8:'8bd6',0x3223cea:'413bf5',
        0x3223ced:'0f8c50050000',
        # Legacy pillar uses raw4octave atXZ*.25 and roof1 atXZ/512;
        # min(first,abs(surface)), ceil(abs(roof)*50)+14, no modern scales.
        0x3469b8f:'80b8e000000000',0x3469c10:'488b4f48',
        0x3469c24:'f3410f59d3',0x3469c29:'f3410f59cb',
        0x3469c2e:'e86d68beff',0x3469c45:'410f54d9',
        0x3469c49:'f30f5df3',0x3469c4d:'410f2ff2',0x3469c51:'766d',
        0x3469c53:'f30f593db9ecf900',0x3469c5b:'488b4f50',
        0x3469c5f:'f3440f5905acecf900',0x3469c6f:'e82c68beff',
        0x3469c78:'f30f59f6',0x3469c7c:'410f54c1',
        0x3469c83:'f30f5905f5fdf900',0x3469c8b:'f30f593555faf900',
        0x3469c93:'f30f2cc8',0x3469c97:'f30f2ac9',
        0x3469c9b:'8d4101',0x3469c9e:'0f2fc8',0x3469ca1:'0f42c8',
        0x3469ca4:'f3440f2ae1',0x3469ca9:'f3440f5825c2fcf900',
        0x3469cb2:'f3440f5de6',0x3469cb7:'f3440f5825f8fdf900',
        # Legacy3469af0 painting: ordinary-order depth, exclusive scan floor,
        # fill air/water below floor-35+truncated height before quota check.
        0x3469da8:'ff5028',0x3469db9:'f3410f59c3',0x3469dbe:'f30f58c1',
        0x3469dca:'f30f5805c6f9f900',0x3469dd2:'f30f2cc0',
        0x3469ddd:'e8483e7900',0x3469e15:'ffce',0x3469e1c:'413bf0',
        0x3469e1f:'0f8e42060000',0x3469e67:'483b08',
        0x3469e7e:'85c9',0x3469e82:'83f905',0x3469e87:'f3410f2cc4',
        0x3469e8c:'418d48dd',0x3469e90:'03c8',0x3469e92:'3bf1',
        0x3469e94:'7d17',0x3469e9d:'4b8904ca',0x3469ea8:'c644243901',
        0x3469eb2:'4183f80f',0x3469eda:'bdffffffff',
        0x3469f06:'837c243c00',0x3469f0b:'c644243000',
        0x3469f61:'8d41fc',0x3469f68:'8d4101',
        0x3469fc0:'03ea',0x3469fc2:'3bf0',
        0x3469fdc:'8d045517000000',0x346a072:'8d4203',
        0x346a08a:'8d4140',0x346a0ba:'e8610b0000',
        0x346a1f9:'41b301',0x346a21a:'4c3bff',0x346a2ce:'ffcd',
        0x346a2d0:'4584db',0x346a391:'e88a080000',
        0x346a444:'807c243900',0x346a450:'41ffc0',0x346a45e:'413bf0',
        0x346a461:'0f8fc9f9ffff',
        # Legacy band lookup: simplex(X/512,Z/512), nearbyintf(noise*2),
        # wrapping int32 add then signed %64 (negative indices not safe).
        0x346ac44:'f30f5915c8dcf900',0x346ac4c:'f30f590dc0dcf900',
        0x346ac54:'e84758beff',0x346ac59:'f30f58c0',
        0x346ac5d:'ff15c536c200',0x346ac63:'f30f2cc0',
        0x346ac67:'8d4b40',0x346ac6a:'03c8',0x346ac6c:'81e13f000080',
        0x346ac72:'7d07',0x346ac74:'ffc9',0x346ac76:'83c9c0',
        0x346ac79:'ffc1',0x346ac80:'4863c1',0x346ac83:'0fb6443808',
        0x346a5ae:'4533c0',0x346a64e:'4533c0',0x346a748:'4533c0',
        0x346a5b1:'488d95300a0000',0x346a651:'488d95300a0000',
        0x346a74b:'488d5510',0x346a5c6:'498d4648',
        0x346a666:'498d4650',0x346a75d:'498d4658',
        # Legacy setup: 4+1 octave fields share MT A; a fresh MT B builds
        # one band-offset octave, then feeds the 64-entry band generator.
        0x346a63c:'c70301000000',0x346a65b:'e8305dbeff',
        0x346a736:'c70301000000',0x346a752:'e8395cbeff',
        0x346a951:'488d5510',0x346a958:'e863000000',
        0x346a9ca:'660f6f052e10fa00',0x346a9d5:'0f114108',
        0x346a9df:'0f114118',0x346a9e6:'0f114128',0x346a9ea:'0f114138',
        0x346a9f3:'ba05000000',0x346a9fb:'ff5008',
        0x346aa01:'8d5901',0x346aa04:'83fb40',0x346aa0c:'c644280901',
        0x346aa11:'ffc3',0x346aa1b:'ba04000000',0x346aa2b:'83c002',
        0x346aa35:'ba03000000',0x346aa48:'8d5801',0x346aa43:'ba40000000',
        0x346aa6b:'41c644110804',0x346aa84:'ba04000000',
        0x346aa8f:'83c002',0x346aaa3:'ba03000000',0x346aab6:'8d5802',
        0x346aad9:'43c64402080c',0x346aaf2:'ba04000000',
        0x346aafd:'83c002',0x346ab13:'ba03000000',0x346ab26:'8d5801',
        0x346ab49:'43c64402080e',0x346ab62:'ba03000000',0x346ab6d:'83c003',
        0x346ab93:'ba10000000',0x346ab9e:'83c004',0x346aba1:'4403e0',
        0x346aba4:'4183fc40',0x346abbf:'c6442b0800',
        0x346abc4:'83ff01',0x346abcf:'ff5020',0x346abd6:'c6442b0708',
        0x346abdb:'83ff3f',0x346abe6:'ff5020',0x346abed:'c6442b0908',
        0x346abfc:'4983ef01',0x346ac00:'758e',
        0x2eaee6f:'48890d6a0d5502',0x2eaed89:'e802dafdff',
        0x2eae069:'e84205feff',0x2e8c92e:'89742430',
        0x2e8c963:'c744245801000000',0x2e8c99d:'c7458002000000',
        0x2e8c9da:'c745a803000000',0x2e8ca0d:'c745d004000000',
        0x2e8ca40:'c745f805000000',0x2e8ca66:'c7452006000000',
        0x2e8ca8c:'c7454807000000',0x2e8cab2:'c7457008000000',
        0x2e8caeb:'c7859800000009000000',0x2e8cb23:'c785c00000000a000000',
        0x2e8cb6b:'c785e80000000b000000',0x2e8cba3:'c785100100000c000000',
        0x2e8cbea:'c785380100000d000000',0x2e8cc31:'c785600100000e000000',
        0x2e8cc7a:'c785880100000f000000',
        0x2e8ca5b:'c745006c696d65',0x2e8ca81:'c7452870696e6b',
        0x2e8caa7:'c7455067726179',0x2e8cb12:'c785a00000006379616e',
        0x2e8cb92:'c785f0000000626c7565',
        0x2e8e743:'89742430',0x2e8e779:'c744245801000000',
        0x3bfdc2a:'ff2598074900',0x2eaedfd:'48c705e00d55023b000000',
        0x2eae0dd:'48c705e01c550242000000',0x7c9edb:'41b910000000',
        0x7c9ee6:'e8054f6e02',0x7ca35c:'41b902000000',
        0x7ca367:'e8643d6e02',
        0x2c6cf75:'488b05f4097902',0x2c6cf91:'488b80b8020000',
        0x2c6cf98:'48890511417602',0x2c6cf9f:'488b05d2097902',
        0x2c6cfbb:'488b80b8020000',0x2c6cfc2:'488905a7437602',
        0x3223342:'e899150300',0x325492c:'488d05b583fd01',
        0x32233d8:'e8b3150300',0x32549dc:'488d05a582fd01',
        0x3223468:'e8d3150300',0x3254a8c:'488d052582fd01',
        0x32234ff:'e8ec150300',0x3254b3c:'488d059d80fd01',
        0x3263576:'8898e0000000',0x3263506:'8898e1000000',
        0x322399c:'84c9',0x322399e:'0f84cb010000',
        0x3223c65:'ff5028',0x3223c83:'f30f58c1',0x3223c87:'f30f2cc0',
        0x3223d2c:'80780800',0x3223d30:'0f850d050000',
        0x3223d83:'483b08',0x3223d86:'0f84b7040000',
        0x3223d98:'833800',0x3223da3:'4584ed',
        0x3223daf:'4b8904c1',0x3223dba:'c644242201',
        0x3223dd0:'837c24240f',0x3223df9:'41bcffffffff',
        0x3223e14:'483b08',0x3223e1d:'4183fcff',
        0x3223e40:'85d2',0x3223e61:'4533e4',0x3223e71:'4403e2',
        0x3223e81:'807d1100',0x3223e8b:'8d045521000000',
        0x3223f10:'8d420a',0x3223f24:'8d81c0000000',
        0x3223f51:'3c10',0x3223f75:'41b301',
        0x3224004:'c644242001',0x32240cb:'41ffcc',
        0x32241fc:'48891cc8',0x3224230:'ff442424',
        0x1edb67c:'450fb6c0',0x1edb680:'443b4234',
        0x1edb699:'488b8ba0020000',0x1edb6a0:'664123c1',
        0x1edb6a4:'66440bc0',0x1edb6bf:'488b04d1',
        0x3223aba:'0f54f7',0x3223abd:'f3410f5df1',
        0x3223acb:'410f2ff2',0x3223acf:'767c',
        0x3223b09:'f30f59f6',0x3223b0d:'0f54c7',
        0x3223b20:'f30f2cc8',0x3223b2e:'0f42c8',
        0x3223b3f:'f3440f5dd6',
        0x305336b:'83f801',0x3053388:'ff5050',
        0x30533ad:'448b6c2420',0x305340b:'418bd5',
        0x305348a:'ffd7',0x3219971:'ff5010',0x321997f:'ff5018',
        0x32199d4:'48334d08',0x3219a27:'48335510',
        0x3219a1b:'488d051e380102',
        0x3219b6b:'4c895310',0x3219b6f:'48894b08',
        0x3219b93:'48895808',0x3219b97:'488d0dfa360102',
        0x3219ba1:'48897010',
        0x3219c41:'4c8d0df0a11b01',0x3219c65:'e866fcffff',
        0x3219cda:'c74424480000803f',0x3219d21:'41b8f8ffffff',
        0x3219d35:'e8b695e3ff',0x3219d48:'41b8f8ffffff',
        0x3219e6a:'4c8d0de79f1b01',0x3219e90:'e83bfaffff',
        0x3219f0a:'c745880000803f',0x3219f11:'c7458c0000803f',
        0x3219f18:'c745900000803f',0x3219f69:'41b8faffffff',
        0x3219f90:'41b8faffffff',0x321a096:'4c8d0ddb9d1b01',
        0x321a0bc:'e80ff8ffff',0x321a136:'0f280553261f01',
        0x321a18e:'41b8feffffff',0x321a1b5:'41b8feffffff',
        0x321a2c4:'4c8d0d55aa1b01',0x321a2ea:'e8e1f5ffff',
        0x321a35e:'c74424480000803f',0x321a3a2:'41b8f8ffffff',
        0x321a3c6:'41b8f8ffffff',
        0x32249b4:'488d4b18',0x32249db:'e8d0f3e2ff',
        0x32249f0:'e8bbf3e2ff',0x32249f5:'f30f58f0',
        0x32249f9:'f30f597330',0x3224a09:'e86a068900',
        0x3ab5078:'ff25f2925d00',0x3224a23:'f30f2cc0',
        0x3224a27:'03c7',0x3224a29:'4c63c0',
        0x3224a36:'4981c0c0000000',0x3224a3d:'49f7e0',
        0x3224a4f:'410fb6443008',
        0x3224706:'ba10000000',0x322470b:'41b8c0000000',
        0x3224723:'ba05000000',0x3224731:'8d7901',0x322473f:'c644280901',
        0x3224772:'4183c206',0x3224796:'8d7801',0x32247bb:'41c644110804',
        0x3224816:'8d7802',0x322483b:'41c64411080c',
        0x3224896:'8d7801',0x32248bb:'41c64411080e',
        0x32248fc:'458d7209',0x3224913:'c6442e0800',
        0x322491a:'7e12',0x3224922:'ff5020',0x3224929:'c6442e0708',
        0x322493e:'ff5020',0x3224945:'c6442e0908',
        0x322494d:'ba10000000',0x322495b:'83c004',
        0xef79dd:'a900000008',0xef79e2:'0f97c0',
        0x321e136:'807f7000',0x321e145:'807f6900',
        0x321e17f:'740f',0x321e18b:'e9404f0300',0x321e19a:'e971500300',
        0x325313b:'488d05069cfd01',0x3253142:'488903',
        0x3253273:'488d0df699fd01',0x325327a:'488908',
        0x3224510:'e85bfdffff',0x322429e:'4c63f2',
        0x32242a7:'49bb09c9bcf367e6096a',
        0x32242b4:'48bb157c4a7fb979379e',
        0x3224380:'e85b58ffff',0x32243af:'e82c320300',
        0x32243bb:'488d86c8000000',0x32243cf:'488918',
        0x32244a1:'418bd6',0x32244a8:'e833ada1fd',
        0x32244b5:'e836020000',
        0x346a4e6:'458bf8',0x346a558:'418bd7',0x346a562:'e8794c7dfd',
        0x346a59c:'c70304000000',0x346a5bb:'e8d05dbeff',
        0x346a6f5:'418bd7',0x346a6fc:'e8df4a7dfd',
    }
    for rva,value in anchors.items():
        expected=bytes.fromhex(value);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Mesa anchor mismatch {rva:#x}')
    if pe.data[pe.offset(0x440ba00):pe.offset(0x440ba00)+16]!=bytes([16])*16:
        raise ValueError('Legacy Mesa uncolored fill differs')
    if imported_symbol(pe,0x408e328)!='nearbyintf':
        raise ValueError('Legacy Mesa rounding import differs')
    if struct.unpack_from('<f',pe.data,pe.offset(0x4408914))[0]!=1/512:
        raise ValueError('Legacy Mesa band coordinate scale differs')
    for rva,value in ((0x4408dd0,0.3333333432674408),(0x4409798,3.),
                      (0x440979c,3.1415927410125732),(0x4408d44,.25),(0x4409974,14.)):
        if struct.unpack_from('<f',pe.data,pe.offset(rva))[0]!=value:
            raise ValueError('Legacy Mesa depth/cosine constant differs')
    slots=((0x522cd50,0x32244f0),(0x522cd58,0x3223860),
           (0x522cc78,0x346a4b0),(0x522cc80,0x3469af0),
           (0x522d290,0x3219b00),(0x522ccf8,0x2fc8db0),
           (0x522cc98,0x2fc8d40),(0x522ccc8,0x3263540),(0x522cbf0,0x32634d0))
    for slot,target in slots:
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Mesa vtable mismatch {slot:#x}')
    for rva,name in ((0x43d3e38,'clay_bands_offset'),(0x43d3e58,'badlands_surface'),
                     (0x43d3e78,'badlands_pillar'),(0x43d4d20,'badlands_pillar_roof')):
        expected=('minecraft:'+name).encode()+b'\0';at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Mesa noise name mismatch {rva:#x}')
    for rva,name in ((0x43d5878,'clay_material'),(0x43d5440,'hard_clay_material'),
                     (0x43d5458,'bryce_pillars'),(0x43d5468,'has_forest'),
                     (0x42d005c,'color'),(0x43b56a0,'dirt_type')):
        expected=name.encode()+b'\0';at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Mesa attribute name mismatch {rva:#x}')
    for rva,name in ((0x42d0094,'white'),(0x42d00bc,'orange'),(0x4329690,'magenta'),
                     (0x4329680,'light_blue'),(0x42d00c4,'yellow'),(0x4329774,'silver'),
                     (0x42d00a4,'purple'),(0x432976c,'brown'),(0x42d00b4,'green'),
                     (0x42d0080,'red'),(0x42d0084,'black'),
                     (0x42c592c,'normal'),(0x43b56ac,'coarse')):
        expected=name.encode()+b'\0';at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Mesa enum name mismatch {rva:#x}')
    if struct.unpack_from('<4f',pe.data,pe.offset(0x440c790))!=(1.,1.,1.,1.):
        raise ValueError('Mesa pillar amplitudes differ')
    for rva,value in ((0x4409984,15.),(0x4409914,8.25),(0x4409320,1.5),
                      (0x4409a80,50.),(0x44096e8,2.5),(0x44099c0,24.),(0x4409ab8,64.)):
        if struct.unpack_from('<f',pe.data,pe.offset(rva))[0]!=value:
            raise ValueError(f'Mesa pillar constant differs {rva:#x}')
    print(f'Verified {len(anchors)} Mesa instruction anchors and {len(slots)} vtable slots.')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',required=True)
    audit(p.parse_args().exe)
