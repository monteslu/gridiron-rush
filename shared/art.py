import sys,math
from PIL import Image,ImageDraw,ImageFont
from typeface import glyphs,letters
gb=sys.argv[1]=='gb'
print('#define STEP '+('2' if gb else '4'))
def emit(n,data,t='unsigned char'):
 print('static const '+t+' '+n+'[]={')
 for i in range(0,len(data),32):print(','.join(map(str,data[i:i+32]))+',')
 print('};')
emit('steps',[(i*r*(2 if gb else 4)+35)//70 for r in [19,30,40] for i in range(50)])
emit('yard',[round(i*.512) for i in range(1700)],'unsigned int')
emit('rung',[min(99,i*16//100) for i in range(660)])
notes=[62,0,65,67,69,0,72,0,69,65,62,0,0,60,62,0,58,0,62,65,67,0,65,0,60,0,64,67,69,67,64,0,
       65,69,72,0,74,0,69,0,65,0,62,65,69,0,67,0,64,67,72,0,70,0,69,65,64,61,57,0,61,0,0,0]
def freq(n):
 f=440*2**((n-69)/12)
 return (round(2048-131072/f) if gb else round(f*16777216/985248)) if n else 0
emit('tune',[freq(n) for n in notes],'unsigned int')
emit('bass',[freq(n) for n in [50,45,50,53,46,41,48,43,41,48,50,45,48,43,45,49]],'unsigned int')
def pic(w,h,b=0):
 a=Image.new('L',(w,h),b);d=ImageDraw.Draw(a);d.fontmode='1';return a,d
def pixels(a):
 p=a.load()
 return [sum(((p[x+i,y+j]>>plane)&1)<<(7-i) for i in range(8)) for y in range(0,a.height,8) for x in range(0,a.width,8) for j in range(8) for plane in range(2 if gb else 1)]
glyphs.update({'3':'1e01010e01011e','4':'02060a121f0202','5':'1f101e0101011e','6':'0e10101e11110e','7':'1f010204080808','8':'0e11110e11110e','9':'0e11110f01010e',':':'00040400040400','!':'04040404040004','/':'01010204081010'})
sheet,d=pic(128,128)
for n in range(32,96):
 x=(n%16)*8;y=n//16*8
 letters(d,x+4,y+4,chr(n),3 if gb else 1)
for n in range(10):
 a,b=pic(8,8,1 if gb else 0)
 letters(b,4,4,str(n),0 if gb else 1)
 if not gb:
  a,b=pic(8,8)
  for j,row in enumerate(["75557","26227","71747","71717","55711","74717","74757","71111","75757","75717"][n]):
   for i in range(3):
    if int(row)&(4>>i):b.point((i*2+1,j+1),1)
 sheet.paste(a,(n*8,48))
for n in range(16):
 a,b=pic(8,8,(1 if gb else 0))
 if gb and n in [1,2,3]:
  for x,y in [(1,2),(6,6),(4,0)]:b.point((x,y),2 if gb else 1)
 if n in [2,3]:b.line((0,0,7,0),0 if gb else 1)
 if not gb and n in (2,3,5,8):
  for x in range(0,8,2):b.point((x,4 if n==5 else 0),0);b.point((x+1,4 if n==5 else 0),1)
 if n==3:b.line((0,1,7,1),0 if gb else 1)
 if n==4:b.rectangle((0,0,7,7),3 if gb else 1)
 if n==5:b.line((1,4,5,4),0 if gb else 1)
 if n in (6,7):
  b.rectangle((0,0,7,7),2 if gb else 0)
  for i in range(-8,8,4):b.line((i,7,i+7,0),3 if gb else 1)
  b.rectangle((6 if n==6 else 0,0,7 if n==6 else 1,7),0 if gb else 1)
 if n==8:b.rectangle((0,2,7,5),0 if gb else 1)
 sheet.paste(a,(n*8,0))
if gb:
 for n in range(10):
  a,b=pic(8,8)
  letters(b,3,4,str(n),3)
  b.point((7,3),3);b.point((7,6),3)
  idx=108+n;sheet.paste(a,((idx%16)*8,(idx//16)*8))
 for k in range(16):
  a,b=pic(8,16);dy=[0,1,0,-1][k%4];back=k<4;dark=3;body=3 if back else 1
  if k<8:
   for i,x in enumerate([1,5]):
    y=12+(dy if i else -dy)
    b.rectangle((x,10,x+1,y),dark);b.point((x,11),1);b.line((x,y,x+2,y),dark)
   b.rectangle((1,6,6,10),dark);b.rectangle((2,6,5,9),body)
   for x in (0,6):
    b.rectangle((x,6,x+1,9),dark);b.line((x,7,x+1,7),1)
   b.line((3,7,3,9),1 if back else 3)
   b.rounded_rectangle((1,0,6,6),2,dark);b.rectangle((2,1,5,4),body);b.line((3,1,3,4),1 if back else 2)
   if back:b.line((3,1,3,4),1);b.point((4,2),1)
   if not back:b.line((2,3,5,3),3);b.line((2,5,5,5),2)
   b.point((2,2),1)
  if k==8:b.polygon([(0,7),(7,7),(4,12)],3);b.line((2,8,5,8),1)
  if k==9:b.ellipse((1,4,6,11),3);b.line((3,6,3,9),1);b.point((4,7),2)
  if k==10:b.rectangle((0,6,7,8),3);b.line((0,7,7,7),1)
  if k==11:b.ellipse((0,7,7,13),3);b.rectangle((1,9,4,11),2)
  sheet.paste(a,(k*8,64))
 # Arrange 8x16 OBJ tile pairs sequentially
 raw=pixels(sheet)[:2048]+sum([pixels(sheet.crop((x,64,x+8,80))) for x in range(0,128,8)],[])
else:
 for k in range(32):
  x=(k&1)*4;y=((k>>1)&1)*4;phase=(k>>2)&3
  # VIC multicolor pairs: home white, visitors blue, common outline
  a,b=pic(16,16)
  def dot(i,j,c):
   if 0<=j<16:
    b.point((x+2*i,j),c>>1);b.point((x+2*i+1,j),c&1)
  team=2 if k>=16 else 1
  for j,line in enumerate(['  XX  ',' XTTX ',' XTWX ',' XTTX ','  XX  ','XTTTTX','WTXXTW','XTWWTX',' XTTX ','  XX  ']):
   for i,c in enumerate(line):
    if c!=' ':dot(i,y+j,dict(X=3,T=team,W=1 if team==2 else 2)[c])
  for i in [1,4]:
   dy=[0,1,0,-1][phase]*(1 if i==1 else -1)
   dot(i,y+9,team);dot(i,y+10+dy,3)
  sheet.paste(a,((k%8)*16,64+(k//8)*16))
 raw=pixels(sheet)
emit('tiles',raw)
w=160;im,d=pic(w,64);dark=3 if gb else 1
for yy in [6,10,14,49,53,57]:d.line((0,yy,159,yy),dark)
for yy,text,n in [(14,'GRIDIRON',29),(43,'RUSH',40)]:
 f=ImageFont.truetype('/usr/share/fonts/truetype/liberation/LiberationSans-BoldItalic.ttf',n)
 d.text((80,yy+2),text,anchor='mm',font=f,fill=dark,stroke_width=3,stroke_fill=0)
 d.text((80,yy+2),text,anchor='mm',font=f,fill=dark,stroke_width=1,stroke_fill=dark)
 d.text((80,yy),text,anchor='mm',font=f,fill=1 if gb else 1,stroke_width=1,stroke_fill=0)
 if gb:d.text((80,yy),text,anchor='mm',font=f,fill=2 if yy==14 else 3)
emit('logo',pixels(im))

if not gb:
 # Four multicolor dots per character with black fill and white text.
 mc=[]
 tiny=dict(zip('0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ:-=^!',"""
75557 26227 71747 71717 55711 74717 74757 71111 75757 75717
25755 65656 34443 65556 74647 74644 34553 55755 72227 11152 55655 44447 57755 57555 25552 65644 25573 65655 34216 72222 55557 55552 55775 55255 55222 71247
02020 00700 07070 27000 22202
""".split()))
 for n in range(32,96):
  for row in '0'+tiny.get(chr(n),'00000')+'00':
   mc.append(192+sum((1 if int(row)&(4>>i) else 3)<<(4-2*i) for i in range(3)))
 emit('scorefont',mc)
if gb:
 rows=[]
 for r in range(128):
  base=4 if r<16 or r>96 else 3 if r%8==0 else 2 if r%4==0 else 1
  line=[base]*16
  line[0]=6;line[-1]=7
  if base==1:line[4]=line[11]=5
  if r%8==1 and 17<=r<=97:
   line[2]=line[12]=101-abs(r-57)//8
   line[3]=line[13]=96
  rows+=line
 emit('turf',rows)
