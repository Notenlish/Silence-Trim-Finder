"""Pinned read-only evidence for mountain slope flags and current-block scans."""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe=NativePE(path)
    anchors={
        # Component emplace constructs a temporary at rbp-39; +70..73 are
        # the zero DWORD at rbp+37, then copied to the stored component.
        0x326fb82:'bab6370965',0x326fc41:'e89a6c0000',
        0x32768ff:'33c0',0x327693f:'894537',0x3276950:'488d45c7',
        0x3276954:'4889442420',0x3276961:'e88a000000',
        0x3276a4d:'0fb64b70',0x3276a51:'884f70',
        0x3276a54:'0fb64b71',0x3276a58:'884f71',
        0x3276a5b:'0fb64b72',0x3276a5f:'884f72',
        0x3276a62:'0fb64373',0x3276a66:'884773',
        # Builder component lookup/gating and material resolution.
        0x30a6289:'bab6370965',0x309c176:'e805a10000',
        0x309c186:'e835f9ffff',0x309c19e:'e83dfaffff',0x309c1aa:'e821c7b0ff',
        0x309c1d4:'ff5028', # default thickness float follows steep resolution
        0x322596e:'e9dd63e7ff', # swamp prepass tail -> default309bd50
        0x32255ae:'e99d67e7ff', # frozen prepass tail -> default309bd50
        # Schema literal -> typed bool callback -> component byte.
        0x2fabf39:'488d05e0812202',0x2fabf6e:'f20f1005ca604101',
        0x2fac025:'488d0564802202',0x2fac05a:'f20f1005ce5f4101',
        0x2fac111:'488d05a87f2202',0x2fac146:'f20f1005a25e4101',
        0x2fac20a:'488d059f7f2202',0x2fac23f:'f20f1005995d4101',
        0x2fc8490:'884870',0x2fc8450:'884871',0x2fc8410:'884872',0x2fc83d0:'884873',
        # Presence requires a selected direction and a resolved material.
        0x309bac6:'80797000',0x309bacf:'80797100',
        0x309bad5:'80797200',0x309badb:'80797300',0x309baec:'807b6800',
        # Height helper: signed16 cap, actual current non-air TYPE scan.
        0x309bb16:'440fb74914',0x309bb21:'6641ffc9',
        0x309bb3c:'418b4208',0x309bb43:'c1e004',0x309bb46:'410302',
        0x309bb54:'420fb70442',0x309bb59:'662b4308',
        0x309bb5d:'66413bc1',0x309bb61:'66440f4cc8',
        0x309bb66:'410fbfc9',0x309bb6e:'85c9',0x309bb70:'7e4a',
        0x309bbad:'4c3b00',0x309bbb0:'7512',0x309bbb2:'ffc9',
        0x309bbba:'7fc4',0x309bbbc:'33c0',
        # Local neighbors clamp at chunk boundaries, compare signed height gaps.
        0x309bc05:'83e50f',0x309bc0c:'4183e60f',
        0x309bc24:'418d46ff',0x309bc3b:'0f48c1',0x309bc3e:'418d7e01',
        0x309bc6d:'0f47f8',0x309bc7e:'2bc1',0x309bc80:'807e7100',
        0x309bc86:'83f803',0x309bc89:'0f8f93000000',
        0x309bc8f:'807e7000',0x309bc95:'f7d8',0x309bc97:'83f803',
        0x309bc9a:'0f8f82000000',0x309bca2:'807e7300',0x309bca8:'807e7200',
        0x309bcae:'8d45ff',0x309bcc5:'0f48c1',0x309bcc8:'8d7d01',
        0x309bcf7:'0f47f8',0x309bd08:'2bc1',0x309bd0a:'807e7300',
        0x309bd10:'83f803',0x309bd13:'7f0d',0x309bd15:'807e7200',
        0x309bd1b:'f7d8',0x309bd1d:'83f803',0x309bd20:'7e04',
    }
    for rva,value in anchors.items():
        expected=bytes.fromhex(value);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Steep surface anchor differs {rva:#x}')
    slots=((0x51d4130,0x2fc8480),(0x51d40a0,0x2fc8440),
        (0x51d40d0,0x2fc8400),(0x51d41c0,0x2fc83c0))
    for slot,target in slots:
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Slope callback differs {slot:#x}')
    for rva,name in ((0x43c2040,'north_slopes'),(0x43c2030,'south_slopes'),
        (0x43c1ff0,'west_slopes'),(0x43c1fe0,'east_slopes'),(0x43c2010,'steep_material_adjustment')):
        expected=name.encode()+b'\0';at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Mountain schema string differs {rva:#x}')
    print(f'Verified {len(anchors)} steep-surface anchors, {len(slots)} callbacks and 5 schema strings.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--exe',required=True)
    audit(parser.parse_args().exe)
