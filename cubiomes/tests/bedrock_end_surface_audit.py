"""Read-only pinned End surface builder instruction evidence, not game parity."""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe=NativePE(path)
    anchors={
        0x32483e7:'e854060000', # End generation -> surface driver
        0x3248ae7:'e8f4669ffd', # localMT initialization only
        0x3248baf:'894d90',0x3248bb2:'894598',
        0x3248c56:'e8b5dfe5ff',0x3248c5e:'740e',0x3248c6b:'ff5010',
        0x3248c6e:'fec3',0x3248c77:'0f8223ffffff',
        0x3248c7d:'40fec6',0x3248c89:'0f8201ffffff',
        0x2c8694c:'b903000000',0x2c86951:'e81a0afdff',
        0x2c86956:'48898424387e0000',0x2c86969:'4c8b8424387e0000',
        0x2cc7e32:'4d8bf0',0x2cc7ef0:'4d8bce',0x2cc7efd:'e89e9a0800',
        0x7040f6:'488d1d7b3cbc03',0x704145:'488905f4217204',
        0x2c86979:'488d0dc0f91902',0x2c86980:'e87b140400',
        0x2c86ad7:'488d0d62727702',
        0x32259e1:'b9ffffffff',0x32259f5:'440fbf4814',0x32259fa:'4183e901',
        0x3225a00:'4c8b15b1a41a02', # replacement global53cfeb8
        0x3225a39:'488b82d8000000',0x3225a40:'833800',
        0x3225a43:'7507',0x3225a45:'b9ffffffff',0x3225a4a:'eb26',
        0x3225a4c:'488b05d57e1d02',0x3225a58:'483b10',0x3225a5b:'7515',
        0x3225a5d:'83f9ff',0x3225a60:'7507',0x3225a62:'b901000000',
        0x3225a67:'eb06',0x3225a69:'85c9',0x3225a6b:'7e05',
        0x3225a6d:'ffc9',0x3225a6f:'4d8910',0x3225a72:'4183e901',
        0x3225a76:'7998',0x3225a82:'c3',
        0x2c6e383:'488b05b6f97802',0x2c6e39f:'488b80b8020000',
        0x2c6e3a6:'4889050b1b7602', # default ofhandle53fdd40
    }
    for rva,encoded in anchors.items():
        expected=bytes.fromhex(encoded);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'End surface instruction mismatch {rva:#x}')
    for slot,target in ((0x522ce68,0xb762c0),(0x522ce70,0x32259d0)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'End surface vtable mismatch {slot:#x}')
    at=pe.offset(0x42c7d78)
    if pe.data[at:at+20]!=b'minecraft:end_stone\0':
        raise ValueError('End stone name mismatch')
    print(f'Verified {len(anchors)} End surface instruction anchors and 2 vtable slots.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--exe',required=True)
    audit(parser.parse_args().exe)
