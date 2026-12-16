"""Second, slot-only transcription of native biome-selection branches.

Reads constructor assignments through objdump and checks every emitted token
against the full parameter model. No C generator or client code is executed.
This is a separate handwritten algorithm audit, not a captured game oracle.
"""
import argparse
import struct
import subprocess
from bedrock_native_probe import NativePE
from bedrock_biome_constructor_audit import constructor_slots
from bedrock_biome_parameters_probe import factory_entries


def choices(fields,t,h,positive):
    # Constructor fields are read independently from native MOV assignments.
    index=8*(t*5+h)
    m=fields[0x70+index]
    if positive and fields[0x138+index]:
        m=fields[0x138+index]
    p=fields[0x200+index]
    if positive and fields[0x2c8+index]:
        p=fields[0x2c8+index]
    sh=fields[0x390+index]
    if not sh:
        sh=m

    # Native badlands branches: h<2 sign-dependent, h==2 mesa, h>=3 plateau.
    bad=0x53d13f8
    if h>=3:
        bad=0x53d1400
    elif h<2 and not positive:
        bad=0x53d1450
    mid=m
    slope=m
    if t==4:
        mid=slope=bad
    elif t==0:
        slope=0x53d1588 if h<=1 else 0x53d1590

    beach=0x53d1520
    if t==0:
        beach=0x53d1480
    elif t==4:
        beach=0x53d1508

    # The near-peak branch compares temperature to 3, not just zero.
    near_peak=p
    if t<3:
        near_peak=0x53d1588 if h<=1 else 0x53d1590
    peak=bad
    if t<=2:
        peak=0x53d1580 if positive else 0x53d15f8
    elif t==3:
        peak=0x53d1560

    wind_m=m
    wind_sh=sh
    wind_beach=m if positive else beach
    if t>1 and h<4 and positive:
        wind_m=wind_sh=wind_beach=0x53d1600
    return dict(m=m,mid=mid,slope=slope,p=p,sh=sh,beach=beach,
                near_peak=near_peak,peak=peak,wind_m=wind_m,
                wind_sh=wind_sh,wind_beach=wind_beach)


def slot_sequence(fields):
    result=[]
    def pair(slot):
        result.extend([slot,slot])
    pair(0x53d1550)
    for t in range(5):
        pair(fields[0x20+8*t])
        pair(fields[0x48+8*t])

    # Actual factory call sequence, including repeated negative/positive helpers.
    passes=[('mid',False),('high',False),('peak',False),('high',False),
            ('mid',False),('low',False),('valley',True),('low',True),
            ('mid',True),('high',True),('peak',True),('high',True),('mid',True)]
    for kind,positive in passes:
        if kind in ('mid','low'):
            pair(0x53d1478); pair(0x53d14f0)
        if kind=='valley':
            for slot in [0x53d1500,0x53d14f8]*4+[0x53d14f0,0x53d1500]:
                pair(slot)
        for t in range(5):
            for h in range(5):
                c=choices(fields,t,h,positive)
                if kind=='peak':
                    # Calls 0x346f839..0x346fafe, tokens saved in native
                    # RDI,RBX,[rsp+60],R13,RSI,[rsp+68],R12 respectively.
                    names=['peak','slope','peak','m','p','mid','p','m',
                           'wind_sh','sh','m']
                elif kind=='high':
                    names=['m','near_peak','peak','slope','near_peak','m','p',
                           'mid','p','m','wind_m','sh','m']
                elif kind=='mid':
                    names=['near_peak','slope','near_peak' if t==0 else 'p',
                           'm','mid','p','m','mid']
                    if not positive:
                        names.append('beach')
                    names+=['m','wind_beach','wind_m','sh',
                            'm' if positive else 'beach']
                    if t==0:
                        names.append('m')
                elif kind=='low':
                    names=['mid','slope','m','mid','beach','m','wind_beach',
                           'wind_m','m','beach']
                    if t==0:
                        names.append('m')
                else:
                    names=['mid']
                for name in names:
                    pair(c[name])
    result.extend([0x53d1568,0x53d1570])
    return result


def metadata_sequence(pe):
    def raw(rva):
        return list(struct.unpack_from('<qq',pe.data,pe.offset(rva)))
    full=raw(0x526ba20)
    result=[]
    def pair(temp,humidity,weird,continent=None,erosion=None):
        for depth in [[0,0],raw(0x440a9b0)]:
            result.append([temp,humidity,continent,erosion,depth,weird,[0,0]])
    pair(full,full,full,raw(0x526bb40),full)
    for t in range(5):
        for continent in [0x526bb50,0x526bb60]:
            pair(raw(0x526ba30+16*t),full,full,raw(continent),full)
    remaining=[raw(0x526ba40)[0],raw(0x526ba70)[1]]
    for kind,rva in [
        ('mid',0x440d270),('high',0x440d280),('peak',0x440d290),
        ('high',0x440d2a0),('mid',0x440d2b0),('low',0x440d2d0),
        ('valley',0x440a920),('low',0x440a930),('mid',0x440a940),
        ('high',0x440a950),('peak',0x440a960),('high',0x440a980),('mid',0x440a9a0)]:
        weird=raw(rva)
        if kind in ('mid','low'):
            pair(full,full,weird)
            pair(remaining,full,weird)
        if kind=='valley':
            cold=raw(0x526ba30)
            for temp in [cold,remaining]*4+[remaining,cold]:
                pair(temp,full,weird)
        for t in range(5):
            for h in range(5):
                if kind=='peak': count=11
                elif kind=='high': count=13
                elif kind=='low': count=10+(t==0)
                elif kind=='mid': count=13+(weird[1]<0)+(t==0)
                else: count=1
                for _ in range(count):
                    pair(raw(0x526ba30+16*t),raw(0x526ba80+16*h),weird)
    for humidity,continent in [(full,raw(0x526bbc0)),(raw(0x526bbd0),full)]:
        result.append([full,humidity,continent,full,raw(0x440a970),full,[0,0]])
    return result


def audit(pe,objdump):
    start,end=pe.function(0x346dfb0)
    result=subprocess.run([str(objdump),'-d','-Mintel',
        f'--start-address={pe.base+start:#x}',f'--stop-address={pe.base+end:#x}',
        str(pe.path)],check=True,capture_output=True,text=True)
    expected=slot_sequence(constructor_slots(result.stdout,pe.base))
    actual=factory_entries(pe)
    if len(expected)!=len(actual):
        raise ValueError(f'Entry count differs: {len(expected)} vs {len(actual)}')
    for i,(slot,entry) in enumerate(zip(expected,actual)):
        if int(entry['biome_slot_rva'],16)!=slot:
            raise ValueError(f'Entry {i}: expected slot {slot:#x}, got {entry["biome_slot_rva"]}')
    metadata=metadata_sequence(pe)
    if len(metadata)!=len(actual):
        raise ValueError('Metadata emission count differs')
    for i,(ranges,entry) in enumerate(zip(metadata,actual)):
        for axis,interval in enumerate(ranges):
            if interval is not None and interval!=entry['ranges'][axis]:
                raise ValueError(f'Entry {i}: axis {axis} differs from metadata transcription')
    return len(expected)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True)
    parser.add_argument('--objdump',required=True)
    args=parser.parse_args()
    print(f'{audit(NativePE(args.exe),args.objdump)} biome tokens and metadata match the separate transcription')


if __name__=='__main__':
    main()
