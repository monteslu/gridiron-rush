from PIL import Image,ImageDraw,ImageFont
import random,struct
random.seed(11)
def pack(v):return struct.pack('<H',v)
def pal(s):
 s=s.split()
 return b''.join(pack(sum((int(c[i:i+2],16)>>3)<<(i//2*5) for i in (0,2,4))) for c in s).ljust(32,b'\0')
field='091632 06352e 07553d 086948 09834b 18924b 38a95e 79c482 b9edab f1ffed 122857 1f56b9 35c6fc fdc335 fe5828 fbfcfa'
title='07112a 0a142f 112457 2242a1 2473e8 44beff abf3ff ffffea ffd643 ff9329 ef4526 981d35 4a204e 663889 989dc0 273559'
uniform='000000 0a1532 162757 164aca 2382ff 63dfff fffff4 cedff7 799ac4 64311e c66937 ffb469 f7bd23 fef979 074830 3d1719'
red=uniform.replace('162757 164aca 2382ff 63dfff','64122f be1532 fa3020 ff8854')
pals=pal(field)+pal(title)+b''.join(pal('000000 0a142f '+c+' 254874 0e2147 1d63d9 c13430') for c in ['fff9de','ffdd41','60dcff','ff6940','90ec9d','99afcf'])+pal(uniform)+pal(red)
def tile(im,x,y):
 return bytes(sum(((im[x+i,y+j]>>bit)&1)<<(7-i) for i in range(8)) for base in [0,2] for j in range(8) for bit in [base,base+1])
tiles={bytes(32):0}
def tid(t):
 if t not in tiles:tiles[t]=len(tiles)
 return tiles[t]
def screen(im,p):
 a=im.load()
 return b''.join(pack(tid(tile(a,x,y))|p<<10) for y in range(0,im.height,8) for x in range(0,256,8))
def font(n,style='BoldItalic'):return ImageFont.truetype('/usr/share/fonts/truetype/liberation/LiberationSans-'+style+'.ttf',n)
def label(d,x,y,s,n,c,edge=0,style='BoldItalic'):
 d.text((x,y),s,font=font(n,style),anchor='mm',fill=c,stroke_width=int(bool(edge)),stroke_fill=edge)
def canvas(w,h,c):
 im=Image.new('P',(w,h),c);d=ImageDraw.Draw(im);d.fontmode='1';return im,d
# Eight pixels per yard. Repeat the turf patterns on tile boundaries.
f,d=canvas(256,1152,1)
for y in range(0,1152,8):
 for x in range(8,200,8):
  k=4+((y//40)&1)
  if x in [8,192]:k-=1
  if not 160<=y<960:k=11 if y<160 else 2
  d.rectangle((x,y,x+7,y+7),k)
  for i,j in [(1,6),(5,2),(4,2),(7,4)]:d.point((x+i,y+j),k-1)
  if 160<=y<960:
   for i,j in [(2,4),(3,4),(6,0)]:d.point((x+i,y+j),k+1)
 if y%40==0:
  d.line((8,y,199,y),9 if y%80==0 else 8)
  if y%80==0:d.line((8,y+1,199,y+1),7)
 for x in [52,150]:d.line((x,y,x+5,y),8)
 for x in [8,196]:d.line((x,y,x+3,y),9)
 for x in [0,200]:
  d.rectangle((x,y,x+7,y+7),10)
  for i in range(8):d.line((x+i,y,x+i,y+7),[10,14,14,13,9,9,8,2][i if not x else 7-i])
  if y%40==0:d.rectangle((x,y,x+7,y+4),13)
for n in range(10,100,10):
 y=160+n*8
 for x in [28,180]:label(d,x,y+11,str(min(n,100-n)),15,9,3)
for y,s in [(132,'THUNDER'),(988,'RUSH')]:label(d,104,y,s,29,9,10)
for c,m in [(9,0),(10,2),(11,5)]:
 d.polygon([(78+m,542+m),(130-m,542+m),(127-m,567),(104,585-m),(81+m,567)],fill=c)
d.polygon([(106,546),(119,546),(107,557),(116,557),(95,577),(101,563),(91,563)],13)
# Sideline scoreboard
for y in range(0,1152,8):d.rectangle((208,y,255,y+7),10)
fmap=screen(f,0)
print('field',len(tiles))
t,d=canvas(256,256,1)
for y,c in [(0,2),(22,3),(47,13),(65,11),(75,10),(87,9),(102,8)]:d.rectangle((0,y,255,119),c)
for i in range(68):
 x=random.randrange(256);y=random.randrange(90,113)
 d.rectangle((x,y,x+6,120),12)
 d.point((x+2,y+3),8)
d.rectangle((0,115,255,135),15)
for i in range(500):d.point((random.randrange(256),random.randrange(116,135)),random.choice([4,6,8,10]))
for x in [6,230]:
 for j in range(3):
  for i in range(4):d.rectangle((x+5*i,72+5*j,x+5*i+3,75+5*j),7)
for y,c in [(137,4),(139,5),(141,3),(144,15),(211,15),(214,3)]:d.line((0,y,255,y),c)
for y,c in [(31,1),(29,3),(26,7)]:label(d,128,y,'GRIDIRON',41,c,1)
for y,c in [(69,1),(66,11),(62,8)]:label(d,128,y,'RUSH',54,c,1)
# Mirrored helmets with facemasks
for side in [0,1]:
 a,b=canvas(90,72,0)
 b.ellipse((2,2,65,61),1);b.ellipse((4,4,63,58),11 if side else 3)
 b.ellipse((6,5,62,47),10 if side else 4)
 b.arc((8,7,60,48),193,303,9 if side else 5,4)
 b.arc((12,9,60,54),205,261,7,2)
 b.polygon([(66,27),(46,32),(42,48),(60,64),(72,64)],1)
 b.polygon([(29,15),(42,15),(31,26),(39,26),(17,42),(23,31),(15,31)],7)
 for line in [[(42,39),(77,39),(81,53),(71,66),(57,66),(42,45)],[(50,52),(80,52)],[(63,39),(67,64)]]:
  b.line(line,1,5);b.line(line,14,3);b.line(line,7,1)
 b.ellipse((34,36,46,48),1);b.ellipse((37,39,43,45),14)
 if side:a=a.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
 t.paste(a,(166 if side else 0,68),Image.frombytes('L',a.size,bytes(255 if v else 0 for v in a.tobytes())))
label(d,128,108,'9 ON 9',15,7,1,'Bold')
label(d,128,125,'FOOTBALL',12,8,1,'Bold')
tmap=screen(t,1)
print('title',len(tiles))
exec(open('typeface.py').read())
exec(open('panel.py').read())
fontbase=len(tiles)
for n in range(32,96):
 a,b=canvas(8,8,1)
 if chr(n) in glyphs:letters(b,5,4,chr(n),2)
 else:b.text((4,7),chr(n),font=font(10,'Bold'),anchor='ms',fill=2)
 tiles[(n,)]=len(tiles) # replaced below
 tiles[(n,)]=tile(a.load(),0,0)
bg=b''.join(k if type(k)==bytes else v for k,v in tiles.items())
print('gfx',len(bg))
assert len(bg)<=32768
exec(open('jerseys.py').read())
with open('data.asm','w') as out:
 print('.include "hdr.asm"',file=out)
 for k,v in dict(board=board,zmap=b''.join(pack(round(i*0.32)) for i in range(3501)),art=bg,grass=fmap,logo=tmap,players=sprites,colors=pals).items():
  print('.section "'+k+'data" superfree\n'+k+':',file=out)
  for i in range(0,len(v),32):print('.db '+','.join(map(str,v[i:i+32])),file=out)
  print('.ends',file=out)
open('defs.h','w').write('#define FONT %d\n#define BYTES %d\n#define LARGEBASE %d\n'%(fontbase,len(bg),largebase))
