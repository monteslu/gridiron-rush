# Two OBJ pieces per runner. Keep the 16px-wide silhouettes tight in traffic.
obj,o=canvas(128,128,0)
def put(k,a):obj.paste(a,(k%8*16,k//8*16))
for idx in range(12):
 a,b=canvas(16,24,0)
 front=idx//4==1;side=idx//4==2
 phase=idx%4
 box=b.rectangle
 b.ellipse((0,18,15,23),14)
 for i,x in enumerate([3,9]):
  dy=[0,2,0,-2][phase]*(1-2*i)
  if side:x+=dy
  box((x,14,x+3,20+dy),1)
  box((x+1,15,x+2,19+dy),7)
  box((x+1,17+dy,x+2,18+dy),3)
  box((x,20+dy,x+4,20+dy),1)
  b.point((x+3,19+dy),6)
  box((x+1,15,x+2,16+dy//2),6)
 box((3,11,12,16),1);box((4,14,11,15),8);box((5,15,9,15),7)
 box((3,7,12,14),2);box((4,8,11,13),3);box((5,8,10,12),4)
 box((5,14,10,14),1);box((7,14,8,14),12)
 # Padded shoulders, two bands, gloves and swinging forearms
 for i,x in enumerate([0,11]):
  dy=[0,-1,0,1][phase]*(1-2*i)
  y=7+dy
  b.rounded_rectangle((x,y,x+4,y+7),1,1)
  box((x+1,y+2,x+3,y+4),2)
  box((x+1,y+1,x+3,y+2),4)
  box((x+1,y+1,x+2,y+1),5)
  box((x+1,y+3,x+3,y+3),6)
  box((x+1,y+4,x+3,y+4),12)
  box((x+1,y+5,x+2,y+6),10);b.point((x+1,y+5),11)
  box((x+1,y+7,x+2,y+7),7)
  box((x+1,y+8,x+2,y+8),1)
 for x in [6,9]:
  box((x,10,x,13),6);b.point((x-1,10),7)
 if side:
  box((5,10,9,11),3);box((6,11,8,13),1);box((6,12,8,13),10)
  box((8,13,10,14),7)
 # Reflected light, central helmet stripe and a dark facemask.
 x=4 if side else 3
 y=phase%2
 b.rounded_rectangle((x,y,x+9,y+9),3,1)
 b.rounded_rectangle((x+1,y+1,x+8,y+7),2,2)
 b.rounded_rectangle((x+1,y+1,x+8,y+6),2,4)
 box((x+2,y+2,x+6,y+3),5);box((x+2,y+2,x+3,y+2),6)
 box((x+4,y+1,x+5,y+6),6);box((x+4,y+7,x+5,y+7),8)
 b.point((x+1,y+5),7);b.point((x+8,y+5),7)
 if front or side:
  l=x+(5 if side else 2)
  box((l,y+4,x+8,y+6),1)
  box((l,y+5,x+7,y+6),10)
  b.point((x+6,y+5),1);b.point((l+1,y+5),1)
  box((l,y+7,x+8,y+7),7);box((l+1,y+8,x+7,y+8),1)
  box((l+1,y+8,x+6,y+8),8)
 else:box((x+3,y+8,x+6,y+8),7)
 put(idx,a.crop((0,0,16,16)))
 put(idx+24,a.crop((0,16,16,32)))
 if idx==1:put(12,a.crop((0,4,16,20)).rotate(90))
for idx in range(13,17):
 a,b=canvas(16,16,0)
 if idx==13:
  b.ellipse((4,3,11,13),1);b.ellipse((5,4,10,12),9);b.ellipse((5,4,9,10),10)
  b.line((6,6,6,9),11);b.line((8,6,8,10),6)
  b.line((7,7,9,7),7);b.line((7,9,9,9),7)
 if idx==14:
  b.polygon([(2,8),(13,8),(8,15)],1);b.polygon([(4,9),(11,9),(8,13)],12);b.line((4,9,11,9),13)
 if idx==15:b.line((0,8,15,8),12);b.line((0,7,15,7),13)
 if idx==16:b.line((0,7,15,7),6);b.line((0,8,15,8),5)
 put(idx,a)
sprites=b''.join(tile(obj.load(),x,y) for y in range(0,80,8) for x in range(0,128,8))
