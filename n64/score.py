"""Render 'Fourth & Loud' to a companded 16 kHz sample bank for the N64.
Requires NumPy, libfluidsynth 2.x and a GM soundfont (set SOUNDFONT).
The generated assembly is supplied so building the game needs none of these.
"""
import ctypes as ct
import ctypes.util, os, wave
from pathlib import Path
import numpy as np
lib=ct.CDLL(ctypes.util.find_library("fluidsynth"))
P,I,S,F=ct.c_void_p,ct.c_int,ct.c_char_p,ct.c_double
def fn(name,result,*args):
    f=getattr(lib,name); f.restype=result; f.argtypes=args
    return f
settings=fn("new_fluid_settings",P)()
fn("fluid_settings_setnum",I,P,S,F)(settings,b"synth.sample-rate",32000)
fn("fluid_settings_setnum",I,P,S,F)(settings,b"synth.gain",0.42)
fn("fluid_settings_setint",I,P,S,I)(settings,b"synth.chorus.active",0)
synth=fn("new_fluid_synth",P,P)(settings)
sf=os.environ.get("SOUNDFONT","/usr/share/sounds/sf2/TimGM6mb.sf2")
assert fn("fluid_synth_sfload",I,P,S,I)(synth,os.fsencode(sf),1)>=0
on=fn("fluid_synth_noteon",I,P,I,I,I)
off=fn("fluid_synth_noteoff",I,P,I,I)
write=fn("fluid_synth_write_float",I,P,I,P,I,I,P,I,I)
program=fn("fluid_synth_program_change",I,P,I,I)
cc=fn("fluid_synth_cc",I,P,I,I,I)
# Trumpets, tenor sax, brass ensemble, finger bass, funk guitar,
# electric piano, overdriven guitar, trombone and drums.
for ch,patch,vol,room in [(0,56,102,32),(1,66,87,25),(2,61,86,30),(3,33,123,3),
                          (4,28,91,10),(5,4,72,24),(6,29,73,12),(7,57,96,20),(9,0,117,9)]:
    program(synth,ch,patch);cc(synth,ch,7,vol);cc(synth,ch,91,room)
step=3750 # one sixteenth at 128 BPM
length=24*16*step
events=[]
def note(ch,n,t,d,v):
    a=round(t*step); b=round((t+d)*step)
    events.extend([(a,1,ch,n,v),(b,0,ch,n,0)])
# D minor. Eight-bar call and response, breakdown, final chorus.
roots=[38,34,41,36,38,34,31,33,38,38,36,36,34,31,33,33,38,34,41,36,34,36,38,33]
hooks=[
 [(0,74,2.6),(3,77,1),(4,81,3),(8,79,1.5),(10,77,1.5),(12,74,3)],
 [(2,70,1.5),(4,74,1.5),(6,77,4.5),(12,74,1),(14,72,1)],
 [(0,69,2.6),(3,72,1),(4,77,3),(8,81,2),(11,79,1),(12,77,3)],
 [(0,76,4),(6,72,2),(10,67,2),(13,72,2)],
 [(0,74,2),(3,74,1),(4,77,2),(6,81,3),(10,84,1.8),(12,81,3)],
 [(0,82,4.8),(6,81,1.5),(8,77,3),(12,74,3)],
 [(0,79,2.5),(3,77,1),(4,74,2),(6,70,2.5),(10,74,2),(12,77,3)],
 [(0,76,3),(4,73,3),(8,69,2),(11,73,1),(12,76,1),(14,81,1)]]
for i,r in enumerate(roots):
    t=i*16
    third=3 if r in (31,38) else 4
    chord=[r+24,r+24+third,r+31]
    if r>37:chord[2]-=12
    # Syncopated bass, octave pops and approach notes.
    for k,interval,dur,vel in [(0,0,2.7,116),(3,12,.7,88),(4,0,1.6,108),(6,7,1.7,100),
                                (8,0,2.6,119),(11,12,.75,95),(12,7,1.6,103),(14,0,.95,100)]:
        note(3,r+interval,t+k,dur,vel)
    note(3,roots[(i+1)%24]-1,t+15,.8,80)
    for k in ([0,3,6,8,10,14] if i%2==0 else [0,4,7,10,11,14]):
        note(9,36,t+k,.7,117 if k in (0,8) else 97)
    for k in (4,12):
        note(9,38,t+k,.8,119);note(9,39,t+k+.07,.6,83)
    for k in range(0,16,2):
        note(9,46 if k==14 and i%2 else 42,t+k,.9,86 if k%4==0 else 62)
    if i in (0,4,8,12,16,20,22):note(9,49,t,3,96)
    if i%4==3:
        for k,n in enumerate([38,38,47,45,43,41]):
            note(9,n,t+12+k*.65,.5,83+6*k)
    for n in chord:
        for k in (2,6,11,14):note(4,n,t+k+.05,1.1,80 if k!=6 else 98)
        note(5,n,t,6,73);note(5,n,t+8,5,68)
        if i<8 or i>=16:
            for k in (0,6,12): note(2,n,t+k,1.6,93)
    if 8<=i<16:
        for k,n in enumerate([0,7,12,7,third,7,12,14]):
            note(5,r+12+n,t+k*2,1.7,88)
        for k,n,d in [(0,0,2),(3,third,1),(4,7,3),(8,12,3),(12,7,2)]:
            if i%2==0:note(1,r+24+n,t+k,d,106)
            else:note(7,r+24+n,t+k,d,110)
        for n in chord:
            for k in (6,10,14):note(2,n,t+k,1.2,99)
    else:
        phrase=hooks[i%8]
        if i==20:phrase=hooks[1]
        if i==21:phrase=hooks[3]
        if i==22:phrase=hooks[0]
        for k,n,d in phrase:
            note(0,n,t+k,d*.94,109 if k%4==0 else 96)
            note(1,n-12,t+k+.07,d*.87,88)
            if i>=16:note(6,n-12,t+k,d*.92,91)
        for k in (0,8):
            note(7,r+12,t+k,2.7,96)
# Pre-roll one cycle so reverb and cymbal tails continue across the seam.
buf=np.zeros((length*2,2),dtype=np.float32)
def render(a,b):
    if b>a:assert write(synth,b-a,buf.ctypes.data,a*2,2,buf.ctypes.data,a*2+1,2)==0
pos=0
for loop in range(2):
    for when,attack,c,n,vel in sorted(events):
        here=when+length*loop
        render(pos,here);pos=here
        if attack:on(synth,c,n,vel)
        else:off(synth,c,n)
render(pos,length*2)
mix=buf[length:].mean(axis=1).astype(float)
# Add a short pitch-swept kick below the GM kit.
for t,attack,ch,n,v in events:
    if attack and ch==9 and n==36:
        x=np.arange(min(6000,length-t))/32000
        mix[t:t+len(x)]+=.095*(v/118)*np.sin(2*np.pi*(53*x+1.75*(1-np.exp(-58*x))))*np.exp(-21*x)
k=np.sinc(np.arange(-24,25)*.45)*np.hanning(49);k/=k.sum()
mix=np.convolve(np.pad(mix,24,mode='wrap'),k,mode='valid')[::2]
mix-=mix.mean()
mix=.72*np.tanh(.255*mix/np.std(mix))
# 8-bit logarithmic samples with a small decode table, 720 kB in total.
q=np.rint(np.sign(mix)*127*np.log1p(255*abs(mix))/np.log(256)).astype(int)
codes=(q+128).astype('u1')
idx=np.arange(256)-128
lut=np.rint(np.sign(idx)*32767*np.expm1(abs(idx)*np.log(256)/127)/255).clip(-32767,32767).astype(int)
with open('music.s','w') as out:
    print('.section .rodata\n.balign 16\n.globl decode\ndecode:',file=out)
    for row in lut.reshape(-1,16):print('.short '+','.join(map(str,row)),file=out)
    print('.globl anthem\nanthem:',file=out)
    for row in np.frombuffer(codes.tobytes(),dtype='>u4').reshape(-1,16):
        print('.word '+','.join('0x%08x'%a for a in row),file=out)
with wave.open('Fourth-and-Loud.wav','wb') as w:
    w.setparams((1,2,16000,0,'NONE','NONE'));w.writeframes(lut[codes].astype('<i2').tobytes())
print('samples',len(codes),'peak',np.abs(lut[codes]).max(),'RMS',round(np.std(lut[codes])))
