"""Read-only capped transition/range/predicate anchors in pinned client."""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe=NativePE(path)
    anchors={
        # Capped property -> array schema -> increasing numeric element visits.
        0x2fbdb60:'e8db800000',0x2fc5cd0:'e8ebbc0000',
        0x2fd1a06:'488d05b30f2002',0x1021236:'4533f6',
        0x1021239:'418bde',0x1021243:'e8d8d3c3ff',
        0x10212a7:'448bc3',0x10212b0:'e8eb400000',
        0x10212c1:'4c8b5118',0x1021330:'895c2420',
        0x102133f:'41ffd2',0x102137c:'ffc3',
        0x1021385:'e896d2c3ff',0x102138a:'3bd8',
        0x102138c:'0f82c5feffff',
        # Element schema wraps a concrete block-material decoder; this path
        # alone does not establish array visitation order.
        0x2fab6d4:'e827a60100',0x2fab761:'488d05587f2202',
        0x2fab785:'48894358',0x2fc5d90:'e8ebb90000',
        0x2fd17cd:'488d05b4112002',0x102070a:'ff5018',
        0x1020a93:'ff5030',0x1020a9c:'e87f430000',
        0x2fb695b:'80780804',0x2fb6999:'e8629ca5ff',
        # Ceiling vector and scalar component setters reached from schema.
        0x2fab180:'e8eb2f0100',0x2fbe1bc:'488d054d6e2102',
        0x2fc873c:'488b5020',0x2fc8740:'488d4818',
        0x2fc8744:'483b5028',0x2fc874a:'498b00',
        0x2fc874d:'488902',0x2fc8750:'48c7420800000000',
        0x2fc8758:'4883410810',0x2fc875e:'e9fd56ffff',
        0x2fab25e:'e8bd2f0100',0x2fbe26c:'488d058d6e2102',
        0x2fab3aa:'e8212f0100',0x2fbe31c:'488d057d6d2102',
        0x2fab4fd:'e87e2e0100',0x2fbe3cc:'488d05ed6d2102',
        0x2fc8705:'48895830',0x2fc8685:'48895838',0x2fc8605:'48895840',
        # Schema field registration and floor-array element callback. The
        # callback appends 16-byte {state, NULL noise} records, never sorts.
        0x2faaf51:'488d15f8704101',0x2faafde:'e82d300100',
        0x2faaff2:'e869060000',0x2fab0e3:'488d3d866f4101',
        0x2fbe05c:'488d05dd6f2102',0x2fbe072:'48895f38',
        0x2fc880c:'488b5108',0x2fc8810:'483b5110',
        0x2fc8816:'498b00',0x2fc8819:'488902',
        0x2fc881c:'48c7420800000000',0x2fc8824:'4883410810',
        0x2fc882a:'e93156ffff',
        0x2faabda:'80794800',0x2faabde:'0f85af010000',
        0x2faac00:'418bde',0x2faac03:'41ffc6',0x2faac37:'448d4101',
        0x2faac40:'e85b500a00',0x2faacd0:'418bde',0x2faacd3:'41ffc6',
        0x2faad16:'448d4101',0x2faad1f:'e87c4f0a00',0x2faad6e:'41c644244801',
        0x304fcc1:'8bda',0x304fccb:'448901',0x304fd3a:'8bd3',
        0x304fd41:'e89af4befd',0x304fd81:'e8aa000000',
        0x2faae03:'483bde',0x2faae08:'33c0',0x2faae1d:'4883f810',
        0x2faae23:'488b03',0x2faae5a:'e801510a00',0x2faae5f:'f30f594520',
        0x2faae67:'0f2fc6',0x2faae6e:'480f46c3',0x2faae81:'488b00',
        0x3252ef2:'488d05678bfb01',0x3252ef9:'488903',
        0x309b500:'895908',0x309b53d:'e85e47fbff',
        0x309b706:'ff5228',0x309b72a:'f30f2cc1',
        0x309b739:'ff5028',0x309b75d:'f3440f2ce1',
        0x309b7bb:'e830f6f0ff',0x309b7ce:'e81df6f0ff',
        0x309b81a:'e84147fbff',0x309b81f:'f30f594320',
        0x309b82f:'7705',0x309b864:'41ffd1',
        0x309b87b:'f7d0',0x309b881:'2b442434',
        0x309b8ad:'ff5018',0x309b8b4:'38442431',0x309b8b8:'0f84fb000000',
        0x309b8c2:'03d3',0x309b8c6:'744c',0x309b909:'e892fcffff',
        0x309b96e:'03c2',0x309b97d:'4403ca',0x309b995:'e806fcffff',
        0x309b9b4:'4488642431',0x309b9dd:'ff5008',0x309b9f4:'ff5010',
        0x309ba1a:'4c8904c8',0x309ba1e:'ffc3',0x309ba27:'0f8263feffff',
        0x309b5c3:'7f0c',0x309b5ca:'443bcf',0x309b5cd:'410f4ff9',
        0x309b5db:'0f8485000000',0x309b627:'ff5018',0x309b62c:'742e',
        0x309b646:'ff5010',0x309b649:'488906',0x309b650:'4503c7',
        0x309b430:'483b1589493302',0x309b440:'483b15295c3302',
        0x309b450:'483b1571493302',0x309b459:'483b15985c3302',
        0x309b462:'483b15075c3302',0x309b46b:'b001',0x309b46e:'32c0',
        0x30a9e3e:'7f0c',0x30a9e40:'83c0fb',0x30a9e45:'7c05',
    }
    for rva,encoded in anchors.items():
        expected=bytes.fromhex(encoded);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Capped instruction mismatch {rva:#x}')
    for slot,target in ((0x520ba68,0x309b4f0),(0x520ba70,0x309b680),
                        (0x5208750,0x309b450),(0x52084d8,0x30a9e30),
                        (0x51d5050,0x2fc8800),(0x51d5020,0x2fc8730),
                        (0x51d5110,0x2fc86d0),(0x51d50b0,0x2fc8650),
                        (0x51d51d0,0x2fc85d0),(0x51d29f0,0x10211e0)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Capped vtable mismatch {slot:#x}')
    for rva,expected in ((0x4409f88,-1.0),(0x4408b64,.0625),(0x4408ac8,.03125)):
        if struct.unpack_from('<f',pe.data,pe.offset(rva))[0]!=expected:
            raise ValueError(f'Capped selection constant mismatch {rva:#x}')
    for rva,name in ((0x43c2050,b'floor_materials'),(0x43c2070,b'ceiling_materials'),
                     (0x43c2060,b'beach_material'),(0x43c2430,b'sea_material'),
                     (0x43c2440,b'foundation_material')):
        at=pe.offset(rva)
        if pe.data[at:at+len(name)+1]!=name+b'\0':
            raise ValueError(f'Capped schema name mismatch {rva:#x}')
    print(f'Verified {len(anchors)} capped instruction anchors, 10 vtable slots and 5 schema names.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--exe',required=True)
    audit(parser.parse_args().exe)
