"""Pinned read-only adjustment filtering/range construction provenance.

This checks pinned native evidence, not expression evaluation or game parity.
"""
import argparse
import struct
from bedrock_native_probe import NativePE
from bedrock_mesa_surface_audit import imported_symbol
from bedrock_temperature_simplex_audit import audit as audit_gradients


def audit(path):
    pe=NativePE(path)
    anchors={
        0x335422d:'4c8dbf300c0000',0x33544bc:'8bd3',
        0x33544c3:'e828430000',0x33544dd:'498907',
        # Modern generator seed property (typed QWORD, zero fallback) enters
        # constructor R8, is preserved in RBX and truncated to EDX above.
        0x31c969b:'80782007',0x31c96a1:'4c8b30',0x31c96a6:'4c8bf3',
        0x31c96f4:'4d8bc6',0x31c96fd:'e86eaa1800',0x33541ad:'498bd8',
        0x3358811:'8bda',0x3358878:'8bd3',0x335887f:'e85c698efd',
        0x3358885:'baea4e0000',0x335888f:'e81c668efd',
        0x33588c2:'c70303000000',0x33588d4:'4533c0',0x33588df:'e8ac7acfff',
        0x30a6099:'ba80fc0002',0x309bf28:'e863a10000',
        0x309c082:'e819a4f0ff',0x309c091:'e89a070000',
        0x324526c:'ff9090010000',0x3245283:'488945a0',
        0x3355260:'488d81300c0000',
        # Ordered native definitions stride3d8, scaled all three coordinates.
        0x2fa64f9:'4c8b29',0x2fa6540:'f3410f105d00',
        0x2fa6549:'f30f59e0',0x2fa6550:'f30f59d1',0x2fa655b:'f30f59c3',
        0x2fa6579:'e8e2a20a00',0x2fa657e:'f30f594320',
        0x2fa6583:'0f2f8774feffff',0x2fa658a:'0f8295030000',
        0x2fa6590:'0f2f8778feffff',0x2fa6597:'0f8388030000',
        # Endpoints roundf, lower clamp0, upper clamp(height-1 argument).
        0x2fa667a:'ff15f07c0e01',0x2fa6680:'f30f5fc7',0x2fa6684:'f3440f2cf8',
        0x2fa6763:'ff15077c0e01',0x2fa6774:'f30f5dc1',0x2fa6778:'f30f2cf0',
        0x2fa68ba:'44897c2478',0x2fa68bf:'8974247c',
        0x2fa690a:'4983460838',0x2fa6925:'4981c5d8030000',
        # Initial top-of-buffer material application, inclusive height endpoints.
        0x309c0d3:'3b51f8',0x309c0d6:'7c4f',0x309c0d8:'3b51fc',0x309c0db:'7f4a',
        0x309c0e3:'480f45d8',0x309c0f2:'4c0f45d8',0x309c101:'4c0f45d0',
        0x309c110:'4c0f45c8',0x309c11f:'4c0f45c0',0x309c127:'4883c138',
        # 3050860 is3D octave sampling, NOT2D30504a0.
        0x3050902:'e8094dc0ff',0x3050907:'f30f5ec6',
        0x305090b:'4881c30c080000',0x3050912:'f3410f59f3',0x3050917:'f30f58f8',
        # Skew, unusual nonpositive floor, unskew, and rank comparisons.
        0x2c55665:'f30f58cc',0x2c55685:'f30f58cf',0x2c55694:'f30f59ce',
        0x2c55698:'f30f58c1',0x2c5569c:'0f2fc2',0x2c5569f:'f3440f2cd0',
        0x2c556af:'440f46d0',0x2c556b3:'0f2fc2',0x2c556b6:'f3440f2cd8',
        0x2c556c6:'440f46d8',0x2c556ca:'f3440f2cc8',0x2c556cf:'0f2fc2',
        0x2c556de:'440f46c8',0x2c556e2:'438d0419',0x2c556e6:'4103c2',
        0x2c556f0:'f3410f59c9',0x2c556f5:'f30f5cc1',0x2c556f9:'f3440f5cc0',
        0x2c55716:'440f2fc4',0x2c55722:'7250',0x2c55724:'0f2fe7',
        0x2c55727:'720e',0x2c55737:'440f2fc7',0x2c5573b:'720c',
        0x2c55776:'0f2fe7',0x2c55779:'7320',0x2c557ad:'440f2fc7',0x2c557b1:'7313',
        # Permutation chain and contribution/sum operation boundaries.
        0x2c5580e:'438d040e',0x2c55870:'458b54840c',0x2c558bc:'428d040e',
        0x2c55983:'418b4c8c0c',0x2c55993:'418b548c0c',0x2c5599e:'458b448c0c',
        0x2c55a1d:'f30f59c7',0x2c55a3e:'f30f59c7',0x2c55a47:'f30f59ef',
        0x2c55a4b:'f30f59e8',0x2c55aa8:'f30f59c7',0x2c55ab1:'f30f59df',
        0x2c55ab5:'f30f59d8',0x2c55b16:'f30f59ce',0x2c55b1f:'f30f59d6',
        0x2c55b23:'f30f59d1',0x2c55b39:'f30f58da',0x2c55b42:'f30f58ec',
        0x2c55b5f:'f30f58dd',0x2c55b72:'f30f591dae3e7b01',
        # noise_frequency_scale schema registration and its default callback.
        0x2fa73cb:'488d3516b04101',0x2fa746e:'e81d9407fe',
        0x2fc8e20:'488b4240',0x2fc8e29:'488b00',0x2fc8e2c:'c7000000803f',
        # Omitted height range callback constructs -FLT_MAX and +FLT_MAX.
        0x2fa722f:'488d15dab14101',0x2fa7368:'e8239507fe',
        0x2fc8eb0:'e9cbeffdff',
        0x2fa7e90:'f30f100d54234601',0x2fa7eb6:'4883c110',
        0x2fa7f00:'f30f100d7c1e4601',0x2fa7f1f:'488d8bd8000000',
        # Driver position: origin X/Z plus column, Y minus dimension minimum.
        0x32450c8:'0fbf88c8000000',0x3245110:'41034e60',
        0x3245114:'418b5664',0x324511c:'41034668',0x3245125:'412bc0',
        0x3245128:'894dd0',0x3245132:'8945d4',0x3245120:'8945d8',
        0x32452a3:'488d4dd0',0x32452b6:'48894d90',0x309c057:'488b4618',
        # Modern biome subchunk selection and last-section fallback.
        0x3245164:'430fb70441',0x3245169:'662bc2',0x324517e:'668945c2',
        0x3245185:'e8d6f98cff',0x2b14b96:'440fb74202',0x2b14b9f:'66c1f804',
        0x2b14ba3:'4c0fbfd0',0x2b14ba7:'4c3bd1',0x2b14baa:'0f83a7000000',
        0x2b14c71:'c64424310f',0x2b14c82:'488b4cc8f8',
        # Eight-block provider lattice hash, three LCG draws and float jitter.
        0x324f8e6:'c1f903',0x324f8ec:'c1f803',0x324f8ef:'69c00fc22f00',
        0x324f8fb:'4869c8f5ffeb06',0x324f9f3:'c1f803',0x324f9f9:'48334da0',
        0x324f9fd:'4869d125b88502',0x324fa04:'4883c20b',0x324fa08:'480fafd1',
        0x324fa0c:'48c1fa10',0x324fa10:'483355a8',0x324fa1e:'4933d3',
        0x324fa21:'490fafd3',0x324fa25:'4883c20b',0x324fa33:'4823d1',
        0x324fa39:'48c1e818',0x324fa44:'f30f59d6',0x324fa48:'f30f5cd7',
        0x324fa4c:'490fafd3',0x324fa6d:'490fafd3',
        # Provider's lattice point classification: cached horizontal climate
        # plus signed-short block Y, then native climate-tree lookup.
        0x324f913:'458bc6',0x324f91e:'e86dde1500',0x324f93e:'e82d36fcff',
        0x324f8d0:'48c744245000000000',0x324f935:'4c8d442450',
        0x324f7b3:'498b4e50',0x324f7ba:'ff9068030000',0x324f7c0:'8bc0',
        0x324f7c2:'488945a8',
        # Surface lower bound: cached 4x4 quart provider, native preliminary
        # height fallback, 16-bit height-minus-eight and dimension minimum.
        0x3244b51:'e8da09e5ff',0x3095568:'48c7410804000000',
        0x30955f5:'ff5008',0x30956f6:'4c8bc9',0x309572c:'4803d0',
        0x309574b:'0fb70c50',0x3095755:'c6430201',0x3095769:'ff5008',
        0x324522b:'41ff5208',0x3245239:'6683ef08',0x3245243:'0fb7b8c8000000',
        0x32452a7:'0fbfc7',0x32452aa:'2b44244c',0x32452ae:'8945ac',
        0x3355347:'e8d4860500',0x3355384:'e827f4ffff',0x335556a:'66458927',
        0x3355571:'41c6470201',
        0x324facf:'4183c608',0x324fad3:'3bfe',0x324faf1:'4183c108',
        0x324fb10:'4183c208',0x3212fb4:'498b28',0x3212ff0:'483bc7',
        0x3212ff3:'7d2d',0x32130a2:'498906',
        0x33ad7c7:'418bf0',0x33ad86c:'0fbfc6',0x33ad89a:'660f6ec0',
        0x33ad8ad:'f30f5905fbb00501',0x33ad8bf:'f30f5cc8',
        0x33ad8d8:'f30f584d14',0x33ad8fd:'f30f59ca',
        # Eight-corner distance and first-minimum tie selection.
        0x2edda05:'8b01',0x2edda07:'83e007',0x2edda4f:'f30f59e0',
        0x2eddaa4:'f30f59d2',0x2eddaa8:'f30f58d1',0x2eddaac:'f30f58d0',
        0x2eddd03:'410f2fc6',0x2eddd10:'410f46fe',0x2eddd14:'450f2fe3',
        0x2eddd1d:'0f46df',0x2eddd20:'450f2fd1',0x2eddd24:'440f46db',
        0x2eddd28:'440f2fc7',0x2eddd2c:'450f46d3',0x2eddd5b:'0f2ff5',
        0x2eddd63:'450f46ca',0x2eddd67:'0f2fe3',0x2eddd6e:'450f46c1',
        0x2eddd72:'410f2fdf',0x2eddd76:'440f47c2',
        # Column adjustment loop consumes five pointer slots, then skips to
        # the next 0x38-byte record; record+0x30 is not used in the loop.
        0x309cb45:'3b38',0x309cb49:'3b7804',0x309cb4e:'488b4808',
        0x309cb7a:'488b4828',0x309cb85:'4883c038',0x309cb8c:'75b7',
        0x2fa68b0:'8b8740020000',0x2fa68b6:'89442470',
    }
    for rva,value in anchors.items():
        expected=bytes.fromhex(value);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:raise ValueError(f'Adjustment anchor differs {rva:#x}')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x5241398))[0]!=pe.base+0x3355260:
        raise ValueError('Modern adjustment noise getter differs')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x51d4c60))[0]!=pe.base+0x2fc8e20:
        raise ValueError('Adjustment frequency default callback differs')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x51d4c90))[0]!=pe.base+0x2fc8eb0:
        raise ValueError('Adjustment height default callback differs')
    for vtable in (0x5184740,0x50fa798,0x5056b70):
        if struct.unpack_from('<Q',pe.data,pe.offset(vtable+0x368))[0]!=pe.base+0x2b781b0:
            raise ValueError('Level seed getter slot differs')
    for slot,target in ((0x5241388,0x3244ad0),(0x5241200,0x3355270),(0x5207e20,0x30956f0)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Lower-bound provider vtable differs at {slot:#x}')
    if pe.data[pe.offset(0x43c23e8):pe.offset(0x43c23e8)+22]!=b'noise_frequency_scale\0':
        raise ValueError('Adjustment frequency schema key differs')
    if pe.data[pe.offset(0x4de6d78):pe.offset(0x4de6d78)+5]!=b'seed\0':
        raise ValueError('Modern generator seed key differs')
    if imported_symbol(pe,0x408e370)!='roundf':raise ValueError('Height endpoint rounding differs')
    for rva,bits in {0x4408dd0:0x3eaaaaab,0x4408cb4:0x3e2aaaab,
                     0x4408f60:0x3f19999a,0x4408ee0:0x3f000000,
                     0x4409a28:0x42000000,0x440a1ec:0xff7fffff,
                     0x4409d84:0x7f7fffff,0x4408838:0x33666666,
                     0x4408eac:0x3ee66666,0x4408c40:0x3e000000}.items():
        if struct.unpack_from('<I',pe.data,pe.offset(rva))[0]!=bits:
            raise ValueError(f'3D simplex constant differs {rva:#x}')
    audit_gradients(path)
    print(f'Verified {len(anchors)} adjustment anchors, modern noise getter and roundf import.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--exe',required=True)
    audit(parser.parse_args().exe)
