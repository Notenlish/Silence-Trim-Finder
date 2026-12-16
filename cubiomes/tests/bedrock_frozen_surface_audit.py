"""Read-only frozen-ocean surface control-flow and float-constant audit.

Checks the pinned 1.18.30.4 client without executing native code. This is
instruction evidence, not an implementation or independent worldgen parity test.
Block global identities and incoming setup seed provenance remain separate work.
"""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe = NativePE(path)
    anchors = {
        0x32451a4: 'e8d7a09ffd', 0x32451a9: '83e003', 0x32451ae: '448d4002',
        0x32451d5: '4c890cd0', 0x3245303: 'e80819e6ff',
        0x3245308: '4885c0', 0x324530b: '740e', 0x3245318: 'ff5010',
        0x2a4a384: '488d9750050000', 0x2a4a38b: '488d8b50050000',
        0x2a4a397: 'e8e4af3fff', 0x2a4a39c: '488d9790050000',
        0x2a4a3a3: '488d8b90050000', 0x2a4a3af: 'e8ccaf3fff',
        0x2a4d1c5: '488d0d74ee9501', 0x2a4d212: 'e829c745ff',
        0x2a4d21c: '488b5808', 0x2a4d22d: '7d03', 0x2a4d22f: '4863db',
        0x2a4d238: 'e8131f0000', 0x1ea99cd: '80782804',
        0x2b6a281: '4c8bf1', 0x2b6b48f: '4d8da650020000',
        0x2b6b4a0: '49890424', 0x2b6b4c2: '498b1424',
        0x2b6b528: 'e843d6edff', 0x2b6b53f: 'e8cceaedff',
        0x2b6b62e: '498b0c24', 0x2b6b637: '498d4c2408',
        0x2a48ba3: '488bf2', 0x2a48f24: '488b16', 0x2a48f2a: 'e821620000',
        0x2a4f15d: '488955b0', 0x2a4f161: 'c645d007',
        0x2a4f165: '4881c150050000', 0x2a4f2d5: '807b2007',
        0x2a4f2df: '488903', 0x2a4f2f4: '488903', 0x2a4f2f7: 'c6432007',
        0x2a4effe: '4881c190050000', 0x2a4f011: '7523',
        0x2a4f01a: '488d8f50050000', 0x2a4f034: '7423',
        0x2a4f043: '7514', 0x2a4f059: '48c70300000000',
        0x2b6b643: 'e89839eeff', 0x2b6b648: '448b00', # seed accessor ->low32
        0x2b6b655: 'e8b63a5300',
        0x309f135: '4489442428', 0x309f173: 'e858b50000',
        0x30aa6f9: '4c8bfa', 0x30aa80c: '458b4708', 0x30aa813: '41ff5108',
        0x2a4f03f: '80792007', 0x2a4f045: '488b09', 0x2a4f04b: '48890b',
        0x70c416: '488d1dabd9bb03', 0x70c465: '48890554d67104', # packed_ice name/hash
        0x2c8c5c8: '488d0df1d41902', 0x2c8c6ce: '488d0d6b187702', # constructor/handle
        0x2c6ebff: '488d0d3af37802', 0x2c6ec16: 'e8f57d0e00',
        0x2c6ec1f: '488905e2117602', # packed_ice state53cfe08
        0x710fea: '488d157fa1bb03', 0x711025: '488905a4aa7104', # snow name/hash
        0x2c81b43: '488d0d869f1a02',
        0x2c6dcdb: '488b80b8020000', 0x2c6dce2: '488905d7337602', # snow default state
        0x322568a: 'c70304000000', 0x322569c: '4533c0',
        0x32256a7: 'e8e4ace2ff',
        0x32256b2: '488d4608', 0x32256c3: '488918',
        0x3225728: 'c70301000000', 0x322573a: '4533c0',
        0x3225745: 'e846ace2ff',
        0x3225750: '488d4610', 0x3225761: '488918',
        0x322523e: '440fbf4224',  # signed sea level
        0x322528a: '4489442424',  # temperature position Y=sea
        0x322528f: 'e8fcc8d7ff',
        0x32252d1: 'e8cab1e2ff',  # four-octave simplex
        0x32252e6: 'f3440f5dc3',  # min(noise, abs(surfaceNoise))
        0x32252f3: '0f869a000000',
        0x3225317: 'e884b1e2ff',  # second simplex
        0x3225331: 'f3450f59c0',  # first value squared
        0x3225336: 'f30f2cc8',
        0x322534d: '0f42c8',  # ceil positive second sample
        0x3225364: 'f3410f5df8',
        0x3225369: '7608',  # warm adjustment only temperature > .1
        0x3225373: '0fbf4724', 0x3225377: 'ffc0',
        0x32253b5: '418d542404', 0x32253ba: 'ff5008',
        0x32253c1: '448d6802',  # snow count limit bounded(4)+2
        0x32253cc: '418d54240a', 0x32253d1: '41ffd0',
        0x32253de: '83c112', 0x32253e7: '03c1',  # sea+18+bounded(10)
        0x32253f4: '0fbf5914', 0x32253f8: '83eb01',
        0x322545b: '483b08', 0x322545e: '0f8406010000', # stop type
        0x3225464: '837d0000',  # material kind0 branch
        0x322546e: '3bd8', 0x3225470: '7d18',
        0x3225476: '3bd8', 0x3225478: '7e10', # strict truncated bounds
        0x3225481: 'ff5028', 0x3225488: '7734', # float > .01
        0x322548a: '837d0005',  # material kind5 branch
        0x32254a0: '0fbf4724', 0x32254a6: '7d38', # below sea
        0x32254a8: '410f2ef6', 0x32254ac: '7432', # lower bound !=0
        0x32254b5: 'ff5028', 0x32254bc: '7622', # float > .15
        0x32254dc: '488934c8', # ice-like replacement
        0x32254e4: 'ba05000000', 0x32254ec: 'ff5008', # every layer bounded5
        0x32254ef: '3bd8', 0x32254f1: '7f1d',
        0x3225529: '483b08', 0x322552e: '453be5',
        0x3225531: '7f2e', # snow count comparison is >, not >=
        0x3225533: '3b9c24d0000000', 0x322553a: '7e25',
        0x3225557: '41ffc4', 0x322555d: '488904d1',
        0x3225561: '83eb01', 0x3225564: '0f89b6feffff',
        0x32255ae: 'e99d67e7ff', # default surface tail
    }
    for rva, encoded in anchors.items():
        expected = bytes.fromhex(encoded)
        at = pe.offset(rva)
        if pe.data[at:at + len(expected)] != expected:
            raise ValueError(f'Frozen surface instruction mismatch {rva:#x}')
    # IEEE-754 bits retain the exact below-.9765625 scale and thresholds.
    constants = {
        0x4408bf0: 0x3dcccccd, 0x44094c8: 0x3fe66666,
        0x4409108: 0x3f79ffff, 0x4409a58: 0x42200000,
        0x440904c: 0x3f4ccccd, 0x4409974: 0x41600000,
        0x440a02c: 0xc0000000, 0x44098dc: 0x40e00000,
        0x44089f0: 0x3c23d70a, 0x4408c88: 0x3e19999a,
    }
    for rva, expected in constants.items():
        if struct.unpack_from('<I', pe.data, pe.offset(rva))[0] != expected:
            raise ValueError(f'Frozen surface float mismatch {rva:#x}')
    for slot, target in ((0x522ce80, 0x32255c0), (0x522ce88, 0x3225220)):
        if struct.unpack_from('<Q', pe.data, pe.offset(slot))[0] != pe.base + target:
            raise ValueError(f'Frozen surface vtable mismatch {slot:#x}')
    for rva, name in ((0x42c9dc8,b'minecraft:packed_ice\0'),(0x42cb170,b'minecraft:snow\0')):
        at=pe.offset(rva)
        if pe.data[at:at+len(name)] != name:
            raise ValueError(f'Frozen surface block name mismatch {rva:#x}')
    at=pe.offset(0x4de6d78)
    if pe.data[at:at+5]!=b'seed\0':
        raise ValueError('Frozen setup seed accessor key differs')
    at=pe.offset(0x43ac040)
    if pe.data[at:at+11]!=b'RandomSeed\0':
        raise ValueError('Persisted seed NBT key differs')
    print(f'Verified {len(anchors)} frozen surface instruction anchors, '
          f'{len(constants)} float constants and 2 vtable slots.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', required=True)
    audit(parser.parse_args().exe)
