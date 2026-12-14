# Fixed narrow side panel. The gameplay layer scrolls behind it.
h,d=canvas(256,224,1)
def rule(y,c):d.line((209,y,254,y),c)
def txt(x,y,s,n,c):letters(d,x,y,s,c)
d.rectangle((208,0,255,223),1)
d.line((208,0,208,223),15)
for y,c,light,name in [(0,3,5,'YOU'),(32,11,10,'CPU')]:
 d.rectangle((209,y,255,y+10),c)
 rule(y,light);rule(y+11,15)
 for x in [211,215,246,250]:d.line((x,y+8,x+3,y+2),light)
 txt(232,y+6,name,9,7)
rule(63,15)
txt(232,70,'HALF 1',9,8)
rule(95,15)
for y,s in [(116,'DOWN'),(141,'TO GO'),(165,'BALL')]:
 rule(y-6,15)
 txt(232,y,s,9,6)
rule(184,15)
rule(201,15)
rule(222,15)
def toMap(im):
 a=im.load()
 return b''.join(pack(0 if x<208 else tid(tile(a,x,y))|0x2400) for y in range(0,224,8) for x in range(0,256,8))
board=toMap(h)
# Alternate team and half labels are handled as text overlays.
largebase=len(tiles)
for sym in '0123456789:':
 a,b=canvas(8,16,1)
 if sym==':':
  for y in (5,10):b.rectangle((3,y,4,y+1),2)
 else:
  for line,(x,y,u,v) in enumerate([(1,2,6,3),(5,3,6,7),(5,8,6,12),(1,12,6,13),(1,8,2,12),(1,3,2,7),(1,7,6,8)]):
   if str(line) in ['012345','12','01643','01623','5612','05623','056234','012','0123456','015623'][int(sym)]:
    b.rectangle((x,y,u,v),2)
  if sym=='1':
   b.rectangle((0,0,7,15),1);b.rectangle((3,2,4,13),2);b.rectangle((1,4,2,5),2);b.rectangle((1,12,6,13),2)
 for part in [0,8]:tiles[('digit',sym,part)]=tile(a.load(),0,part)
