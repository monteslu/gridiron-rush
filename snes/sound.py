"""Small autonomous SPC700 sequencer and BRR instruments for Rush."""
import math,random,struct
rom=bytearray()
def code(*a):rom.extend(a)
def mov(r,v):code(0x8f,v,r)
def dsp(r,v):mov(242,r);mov(243,v)
def addr(x):return struct.pack('<H',x)
for r,v in [(108,32),(13,0),(44,0),(60,0),(77,0),(45,0),(61,0),(93,4),(12,98),(28,98),(92,0)]:dsp(r,v)
for i,(vol,src,sus) in enumerate([(57,0,0x99),(74,1,0xad),(54,2,0x1c),(61,3,0x1b),(48,0,0x1a)]):
 for r,v in enumerate([vol,vol,0,16,src,0xcf,sus]):dsp(i*16+r,v)
dsp(66,0);dsp(67,27)
mov(250,125);mov(241,1);mov(0,0);code(0xcd,0) # X=0
start=len(rom)
for i in range(4):
 for j in range(2):
  mov(242,i*16+2+j);code(0xf5,*addr(0x500+128*(i*2+j)),0xc4,243)
mov(242,76);code(0xf5,*addr(0x900),0xc4,243)
code(0x3d,0xc8,128,0xd0,2,0xcd,0) # increment and wrap X
mov(1,8)
loop=len(rom)
code(0xe4,244,0x64,0,0xf0,8,0xc4,0);dsp(76,16)
code(0xe4,253,0xf0,(loop-len(rom)-4)&255)
code(0x6e,1,(loop-len(rom)-3)&255)
code(0x5f,*addr(512+start))
assert len(rom)<512
rom.extend(bytes(512-len(rom)))
for k in range(4):rom.extend(addr(0x410+k*36)*2)
rng=random.Random(11)
for k in range(4):
 vals=[]
 for i in range(64):
  t=i*math.pi/32
  v=[4*math.sin(t)+1.6*math.sin(t*2)+1.4*math.sin(t*3),6*math.sin(t)+math.sin(2*t),7*math.sin(t),rng.uniform(-7,7)][k]
  vals.append(round(v)&15)
 for i in range(0,64,16):
  code(0xb3 if i==48 else 0xb0)
  for j in range(i,i+16,2):code(vals[j]*16+vals[j+1])
rom.extend(bytes(768-len(rom)))
lead=[62,0,65,67,0,69,0,0,72,69,0,65,0,62,0,0,
 58,0,62,65,0,67,0,65,0,62,0,60,0,0,0,0,
 65,0,69,0,72,0,74,0,0,72,69,0,67,65,0,0,
 64,0,67,0,72,0,70,0,69,0,67,0,64,0,60,0]
bass=[38,34,41,36,38,34,43,33]
tables=[bytearray() for i in range(9)]
for i in range(128):
 b=bass[i//16];j=i%16
 m=lead[i%64]
 if i>=96:m=[67,0,70,0,74,0,77,74,0,70,0,67,0,65,0,0,64,0,69,0,73,0,76,0,73,0,69,0,64,0,61,0][i-96]
 parts=[m,b if j in (0,6,8,14) else b+12 if j in (3,10) else 0,33 if j in (0,6,8,11) else 0,72 if j in (4,12) else 93 if j%4==2 else 0]
 mask=0
 for k,n in enumerate(parts):
  pitch=round(4096*440*2**((n-69)/12)/500) if n else 0
  if n:mask|=1<<k
  for h,v in enumerate(addr(pitch)):tables[2*k+h].append(v)
 tables[8].append(mask)
for block in tables:rom.extend(block)
with open('data.asm','a') as out:
 print('.section "sounddata" superfree\nsong:',file=out)
 for i in range(0,len(rom),32):print('.db '+','.join(map(str,rom[i:i+32])),file=out)
 print('.ends',file=out)
with open('defs.h','a') as out:print('#define SONGSIZE',len(rom),file=out)
