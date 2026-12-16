"""Read-only pinned-PE anchors for climate parsing and frozen modifier wiring.

Anchors were decoded with objdump. This does not prove callback lifecycle,
override precedence, exhaustive absence of other writers, or full game parity.
"""
import argparse
import struct
from bedrock_native_probe import NativePE


def audit(path):
    pe=NativePE(path)
    anchors={
        0x2fa0bc4:'c741300000003f', # constructor default temperature .5
        0x2fa6165:'e8b638f0fe', # temperature named-float read
        0x2fa616d:'f30f1106', # climate component +0
        0x325c7ee:'e8cd1c0100', # writable climate component lookup
        0x325c7f9:'e80299d4ff', # climate parser
        0x326e249:'ba5dc273d7', # climate type key
        0x2fb8c59:'bacf0e3542', # noise-temperature type key
        0x2fa1be6:'833800', # frozen modifier value0
        0x321f9f1:'33f6', # zero used for assignments
        0x321facb:'e8500ed9ff', # resolve frozen_ocean
        0x321faf6:'e8e5130400', # emplace modifier
        0x321fafb:'8930', # store zero
        0x321fb3a:'e8e10dd9ff', # resolve deep_frozen_ocean
        0x321fb61:'e87a130400',
        0x321fb66:'8930',
        0x325c4c5:'488d05c4bd0000', # climate getter callback address
        0x325c4e3:'e8388bd4ff', # register climate fields
        0x2fa5082:'e8a9640100', # construct temperature setter callback
        0x2fbb57c:'488d058d9d2102', # callback vtable51d5310
        0x2fc94f0:'4883c108e957c1fdff', # adjust-this thunk -> setter
        0x2fa566d:'f3410f1030', # input float
        0x2fa569f:'ff5010', # writable registered field getter
        0x2fa56a2:'f30f1130', # registered field write
        0x2fa56aa:'f30f1007', # reload supplied temperature
        0x2fa56b6:'488b03', # dereference biome handle
        0x2fa56c8:'f30f114030', # biome+30 temperature write
        0x2fb6145:'ff5010', # queued biome loader callback
        0x2fc7d30:'4883c108e957b4feff', # queue callback ->2fb3190
        0x2fb31c4:'e857d7ffff', # biome resolution
        0x2fb3284:'e8872b0000', # definition preparation
        0x2fb32f6:'e865310000', # validation gate
        0x2fb3338:'e8932f0000', # apply only after gate succeeds
        0x2fb63c7:'ff5030', # schema virtual application
        0x2fb63d2:'e849ea06fe', # absent-field pass
        0x1024e89:'0fa3c8', # field presence bit
        0x1024e8c:'7238', # present field skips absent-field callbacks
        0x1024eba:'ff5028', # absent-field callback
        0x326df90:'e8fbbc0000', # climate schema constructor
        0x3279cd6:'488d053b04fb01', # schema vtable522a118
        0x1021d39:'e832390000', # collect matching member handler
        0x1021ef6:'ff5018', # present member handler
        0x1021f23:'4981c598000000', # schema field order stride
        0x2fa57e0:'488d05b1e12202', # registered field handler vtable
        0x102070a:'ff5018', # field context -> typed schema apply
        0x2fd34fb:'488dbbf0010000', # captured callable storage
        0x2fd3507:'48896f38', # initial callback null at1f0+38
        0x2fd351a:'ff10', # clone supplied temperature callable
        0x2fd351c:'48894738', # callback pointer at schema+228
        0x10207a4:'4c8b8928020000', # retrieve callback
        0x10207ba:'e801ddc3ff', # JSON tofloat
        0x10207d3:'ff5010', # setter virtual10
        0x313415c:'e8efa80e00', # initialization path modifier setup
        0x31d5f28:'e8238b0400', # second initialization path modifier setup
        0x2b0ad7e:'410fbf96c8000000', # chunk constructor signed minimumY
        0x2b0ad94:'895664', # full int32 chunk originY
        0x32450d9:'662bc1', # relative sea16
        0x3245114:'418b5664', # chunk originY
        0x3245125:'412bc0', # subtract minimumY
        0x3245132:'8945d4', # positionY (not height map)
        0x32452a3:'488d4dd0', # XYZ position address
        0x32452b6:'48894d90', # builder context+18
        0x309c1b7:'488b5618', # XYZ pointer supplied totemperature
        0x309c1be:'e8cd59f0ff',
    }
    for rva,expected in anchors.items():
        expected=bytes.fromhex(expected);at=pe.offset(rva)
        if pe.data[at:at+len(expected)]!=expected:
            raise ValueError(f'Instruction anchor mismatch {rva:#x}')
    for rva,value in ((0x42f05f0,b'frozen_ocean\0'),
                      (0x42f0600,b'deep_frozen_ocean\0'),
                      (0x43c2db0,b'class NoiseBasedTemperatureAttributes>(void) noexcept\0')):
        at=pe.offset(rva)
        if pe.data[at:at+len(value)]!=value:
            raise ValueError(f'Name mismatch {rva:#x}')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x51d5320))[0]!=pe.base+0x2fc94f0:
        raise ValueError('Temperature callback slot mismatch')
    if struct.unpack_from('<Q',pe.data,pe.offset(0x51d4520))[0]!=pe.base+0x2fc7d30:
        raise ValueError('Queued biome callback slot mismatch')
    for slot,target in ((0x522a148,0x1021b10),(0x51d39b0,0x1020640),
                        (0x51d39c0,0x10204f0)):
        if struct.unpack_from('<Q',pe.data,pe.offset(slot))[0]!=pe.base+target:
            raise ValueError(f'Schema callback slot mismatch {slot:#x}')
    print(f'Verified {len(anchors)} instruction anchors, 3 names and setter slot; lifecycle/precedence unresolved.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    audit(parser.parse_args().exe)
