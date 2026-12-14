#include "n64.h"
#define C RGB
#define W C(255,255,241)
#define D C(9,19,42)
#define Y C(255,208,38)
#define O C(255,73,17)
#define B C(33,109,244)
#define M C(128,128,128)
#define R n64_rect
#define text n64_text
#define F(a) ((a)*65536/100)
#define V(x,y,z) ((Vec3){F(x),F(y),F(z)})
#define Q n64_quad3d
#define origin() n64_model(0,0,0,0)
#define GOAL 10000
int abs1(int a){return a<0?-a:a;}
int limit(int v,int a,int b){return v<a?a:v>b?b:v;}
int wave(int n,int s){return (n64_sin((n&255)*65536)*s)>>16;}
typedef struct {int x,z,dir,stun;} Player;
Player man[18];
int kicking,defending,choice;
int offense(int i){return i<5||(i>=10&&i<=13);}
int tick,mode,down,spot,line,carrier,play,air,target,ballx,ballz,high;
int camx,camz,stamina,wait,notice,points,old,paused,evade;
int focusX,focusZ,chase;
enum {TITLE,READY,LIVE,DEAD,OVER,AIM,FLY,SELECT};
enum {STOP,FIRST,TD,LOST,PICK,OUT,RETURN,XP,FG,MISS,PUNT};
int dash,two,pad2,hit2,old2,lastTap,tryPoint,aim,kickX,kickStart,kickEnd;
extern unsigned int second_pad;
void display_text(int,int,int,int,const char *,color);
static int chime;
static const char *rivals[]={"HIGH SCHOOL TEAM","COLLEGE TEAM","PROFESSIONAL TEAM","PLAYOFF TEAM","CHAMPIONSHIP"};
static const int shirts[18]={11,22,28,54,66,92,93,24,21,33,81,87,72,75,55,58,31,46};
static texel pixels[1024];
void textures(){
 for(int i=0;i<1024;i++){
 int y=i/32,x=i%32;
 int r=((x/2)*53+(y/4)*19+(x/2)*(y/4)*7)%13;
 pixels[i]=y%4==3?TEXEL(20,28,47):y%4==0?(x%2?TEXEL(53,42,57):TEXEL(214,164,118)):
 r<3?TEXEL(236,240,234):r<6?TEXEL(214,55,38):r<10?TEXEL(38,99,209):TEXEL(25,47,87);
 }n64_texture(0,pixels);
 for(int i=0;i<1024;i++){
 int x=i%32,y=i/32;
 pixels[i]=(x%8==0||y%8==0)?TEXEL(99,146,196):TEXEL(255,255,247);
 }n64_texture(2,pixels);
 for(int i=0;i<1024;i++){
 int k=(n64_rand()>>16)%18+(i/32%3)*3;
 pixels[i]=TEXEL(26+k,150+k,74+k/2);}
 n64_texture(3,pixels);
 // A transparent single-digit patch for each jersey number.
 static const unsigned char digits[][7]={
 {14,27,27,27,27,27,14},{6,14,6,6,6,6,15},{30,3,3,14,24,24,31},
 {30,3,3,14,3,3,30},{6,14,22,22,31,6,6},{31,24,24,30,3,3,30},
 {14,24,24,30,27,27,14},{31,3,6,6,12,12,12},{14,27,27,14,27,27,14},
 {14,27,27,15,3,3,14}};
 for(int d=0;d<10;d++){
  for(int y=0;y<32;y++)for(int x=0;x<32;x++){
   int painted=y>=2&&y<30&&x&&x<31&&(digits[d][(y-2)/4]&(16>>((x-1)/6)));
   pixels[y*32+x]=painted?TEXEL(255,255,248):0;
  }
  n64_texture(4+d,pixels);
 }
}
void box(int x,int y,int z,int a,int b,int c,color col){
 n64_model(F(x),F(y),F(z),0);n64_box(F(a),F(b),F(c),col);
}
void turf(int x,int z,int w,int l,int h,color col){
 Q(V(x,h,z),V(x+w,h,z),V(x+w,h,z+l),V(x,h,z+l),col);
}
void board(int x,int y,int z,int w,int h,color col){
 Q(V(x,y,z),V(x+w,y,z),V(x+w,y+h,z),V(x,y+h,z),col);
}
void texture(int t,Vec3 a,Vec3 b,Vec3 c,Vec3 d){
 n64_tquad(t,a,b,c,d,M,M,M,M);
}
static const int rush[][7]={{30,17,17,30,20,18,17},{17,17,17,17,17,17,14},{15,16,16,14,1,1,30},{17,17,17,31,17,17,17}};
void word(int endzone){
 for(int j=0;j<4;j++)for(int i=0;i<7;i++)for(int k=0;k<5;k++){
 if(!(rush[j][i]&(16>>k)))continue;
 if(endzone)turf(-910+j*470+k*80+(7-i)*13,10665-i*82,84,85,4,W);
 else board(-730+j*370+k*65+(7-i)*11,1465-i*95,11680,68,98,W);
 }}
void stadium(){
 origin();n64_cull(0);
 // Twin decks, LED rail and floodlights.
 for(int s=-1;s<=1;s+=2){
 for(int i=camz/1000;i<=11;i++){
 int z=i*1000;
 if(z>camz+((mode==TITLE||chase)?9000:3300))break;
 for(int j=0;j<2;j++){
 int x=s*(1770+j*600),y=110+j*485;
 texture(0,V(x+s*600,y+390,z),V(x+s*600,y+390,z+1000),V(x,y,z+1000),V(x,y,z));
 Q(V(x,y,z),V(x,y,z+1000),V(x,y-105,z+1000),V(x,y-105,z),j?D:i%2?B:O);
 Q(V(x,y-16,z),V(x,y-16,z+1000),V(x,y-26,z+1000),V(x,y-26,z),W);
 }
 if(i%3==0){
 int x=s*2680;
 board(x,930,z,22,525,D);
 texture(2,V(x-275,1600,z),V(x+275,1600,z),V(x+275,1360,z),V(x-275,1360,z));}
 }}
 if(!chase&&mode!=TITLE&&camz<6050)return;
 for(int i=-3;i<3;i++){
 int x=i*1000;
 texture(0,V(x,1050,12500),V(x+1000,1050,12500),V(x+1000,0,11000),V(x,0,11000));}
 board(-900,750,11700,1800,900,D);
 board(-855,795,11690,1710,810,B);
 if((chase||mode==TITLE)&&camz<9600)word(0);
 for(int s=-1;s<=1;s+=2){
  board(s*1510-260,875,11850,520,435,D);
  texture(2,V(s*1510-243,1290,11840),V(s*1510+243,1290,11840),V(s*1510+243,892,11840),V(s*1510-243,892,11840));}
 box(0,165,10550,12,165,12,Y);box(0,330,10550,320,11,11,Y);
 for(int s=-1;s<=1;s+=2){
 box(s*318,650,10550,9,320,9,Y);
 box(s*1390,28,10000,10,28,10,O);}
 origin();
}
static int digit[]={0x7b6f,0x2c97,0x73e7,0x73cf,0x5bc9,0x79cf};
// Painted midfield crest. Draw the nested shields before the yellow bolt.
void crest(){
 if(camz>5400||(!chase&&mode!=TITLE&&camz<1500))return;
 for(int j=0;j<3;j++){
  int w=344-j*24,z=5000,h=4;
  color c=j==0?W:j==1?B:D;
  Q(V(-w,h,z+w*3/4),V(w,h,z+w*3/4),V(w*4/5,h,z-w/4),V(-w*4/5,h,z-w/4),c);
  n64_tri3d_nc(V(-w*4/5,h,z-w/4),V(w*4/5,h,z-w/4),V(0,h,z-w),c);
 }
 for(int s=-1;s<=1;s+=2)for(int k=0;k<3;k++){
  int x=s*(320+55*k);
  Q(V(x,4,5095),V(x+s*38,4,5095),V(x,4,4940),V(x-s*38,4,4940),k?W:Y);
 }
 Q(V(-32,5,5176),V(163,5,5176),V(19,5,5026),V(-183,5,4950),Y);
 n64_tri3d_nc(V(-183,5,4950),V(20,5,5026),V(147,5,5026),Y);
 n64_tri3d_nc(V(-18,5,4995),V(147,5,5026),V(-123,5,4794),C(255,161,24));
}
color turfLight(int x,int z,int stripe){
 int edge=abs1(x)*abs1(x)/28000;
 int pool=wave(z/9+x/20,9)+wave(z/14-x/16,5);
 int light=(stripe?142:114)+pool;
 return C(light-edge,light-edge/2,light+8-edge/6);
}
void boundary(){
 for(int s=-1;s<=1;s+=2){
  int x=s*1418;
  turf(x-(s<0?171:0),0,171,10840,2,s<0?C(19,58,120):C(164,43,25));
  turf(s*1580-7,0,14,10840,3,W);
  for(int i=0;i<21;i++){
   int z=i*500;
   if(z<camz||z>camz+4500)continue;
   for(int j=0;j<3;j++){
    int a=z+j*73;
    Q(V(s*1460,4,a),V(s*1540,4,a+38),V(s*1540,4,a+71),V(s*1460,4,a+33),i%2?W:Y);}
   if(i%2==0){
    box(s*1660,24,z,26,24,45,O);origin();
    board(s*1660-17,13,z-46,34,22,W);
   }
  }
 }
}
void field(){
 n64_layer(LAYER_GROUND);
 turf(-1770,-1000,370,12000,0,C(21,89,63));
 turf(1400,-1000,370,12000,0,C(21,89,63));
 turf(-1400,10850,2800,150,0,C(21,89,63));
 for(int i=0;i<20;i++)if(i*500+500>=camz)
 for(int x=-1400;x<1400;x+=400){
 int z=i*500;
 if(z>camz+3600&&!chase&&mode!=TITLE)continue;
 int m=i%2;
 n64_tquad(3,V(x,1,z+500),V(x+400,1,z+500),V(x+400,1,z),V(x,1,z),
  turfLight(x,z+500,m),turfLight(x+400,z+500,m),
  turfLight(x+400,z,m),turfLight(x,z,m));}

 turf(-1400,10000,2800,850,2,B);
 boundary();
 n64_layer(LAYER_DECAL);
 for(int s=-1;s<=1;s+=2)turf(s*1400-20,0,40,10850,3,W);
 for(int j=0;j<=100;j++){
 int z=j*100;
 if(z<camz||z>camz+5300)continue;
 if(j%5==0)turf(-1400,z-5,2800,10,3,W);
 if(z>camz+3100)continue;
 for(int s=-1;s<=1;s+=2){
 if(j%5){
 turf(s*390-20,z-4,40,8,3,W);
 turf(s*1250-28,z-4,56,8,3,W);}
 if(j%10==0&&j&&j<100)n64_tri3d_nc(V(s*865-35,4,z-266),V(s*865+35,4,z-266),V(s*865,4,z-301),W);
 if(j%10==0&&j&&j<100)for(int m=0;m<2;m++){
 int f=digit[m?0:j<=50?j/10:10-j/10];
 for(int k=0;k<15;k++)if(f&(1<<(14-k)))
 turf(s*865-94+m*108+k%3*26,z-74-k/3*28,27,29,4,W);}
 }}
 crest();
 for(int s=-1;s<=1;s+=2){
 turf(1440*s-42,line-35,84,70,4,O);
 turf(1440*s-23,line-16,46,32,5,W);}
 if(!kicking)turf(-1390,spot-6,2780,12,5,C(20,66,221));
 if(!kicking)turf(-1390,line-6,2780,12,6,Y);
 if(camz>6100||chase||mode==TITLE)word(1);
 for(int t=-1;t<=1;t+=2)for(int i=0;i<3;i++)turf(t*(1090+i*100),10110,54,600,4,O);
 n64_layer(LAYER_OBJECT);
}
// Horizontal cross sections for the uniform, helmet and articulated limbs.
// Use shared sine samples to avoid per-vertex trig on the R4300.
typedef struct Ring {int x,y,z,w,d;} Ring;
#define S(x,y,z,w,d) ((Ring){x,y,z,w,d})
void shell(Ring a,Ring b,color base,int sides,int gloss);
void player_light(int yaw);
int gait[18],speed[18];
void player_pitch(int angle);
void uniform(int i,int h,int lean){
 int id=shirts[i],top=lean-31;
 texture(4+id/10,V(-19,h+130,top),V(-1,h+130,top),V(-1,h+96,-25),V(-19,h+96,-25));
 texture(4+id%10,V(1,h+130,top),V(19,h+130,top),V(19,h+96,-25),V(1,h+96,-25));
}
void trim(int y,int z,int h,int d,int w,color c){
 Q(V(-w,y,z),V(w,y,z),V(w,h,d),V(-w,h,d),c);
}
void athlete(int i){
 Player p=man[i];int px=p.x,pz=p.z;
 int low=chase||mode==TITLE;
 if(pz<camz+(low?80:-300)||pz>camz+(low?4300:3150))return;
 if(abs1(px-camx)>(pz-camz)*(low?81:55)/100+(low?340:1030))return;
 int blue=offense(i)!=defending,has=i==carrier&&!air;
 int marked=(two||defending)&&i==choice?1:(!defending||two)&&has;
 if(mode==TITLE&&(pz-camz>820||i==1||i==2))return;
 int detail=has||marked||(mode==TITLE&&(i==12||i==13||i==5||i==6))||(low&&(i==3||i==4)&&pz-camz<900);
 color jersey=blue?C(16,97,255):C(255,55,17),pants=blue?W:C(28,33,58);
 color skin=i%3?C(156,80,47):C(245,163,100);
 color lid=blue?C(255,190,15):W,accent=blue?Y:W;
 int run=(mode==LIVE||mode==READY)&&!p.stun&&speed[i]>2;
 int phase=gait[i]+i*43,stride=run?wave(phase,limit(speed[i]+13,18,49)):0;
 int h=run?abs1(stride)/6:wave(tick*3+i*19,2)-4;
 int dive=(defending||two)&&i==choice&&dash>7;
 int fall=mode==DEAD&&i==carrier&&notice!=TD&&notice!=OUT&&notice!=PICK&&p.stun;
 if(p.stun&&!fall)h=-21;
 n64_cull(0);origin();n64_layer(LAYER_SHADOW);
 for(int j=0;j<256;j+=32){
 int a=wave(j,65),b=wave(j+64,48),c=wave(j+32,65),d=wave(j+96,48);
 n64_gtri(V(px+26,7,pz-19),V(px+26+a-b/2,7,pz-19+b),V(px+26+c-d/2,7,pz-19+d),C(4,36,42),C(21,96,69),C(21,96,69));
 if(marked)Q(V(px+a,8,pz+b),V(px+c,8,pz+d),V(px+c*5/4,8,pz+d*5/4),V(px+a*5/4,8,pz+b*5/4),Y);
 }
 n64_layer(LAYER_OBJECT);
 if(marked)n64_tri3d_nc(V(px-22,9,pz-72),V(px+22,9,pz-72),V(px,9,pz-99),Y);
 player_light(p.dir);n64_model(F(px),0,F(pz),(p.dir&255)*65536);
 if(fall)player_pitch(limit(wait*14,0,63));
 else if(dive)player_pitch(limit((14-dash)*12,0,57));
 if(!detail){
 // Match shin and forearm swing to distance, including planted feet in a huddle.
 for(int s=-1;s<=1;s+=2){
 int z=stride*s,lift=run?limit(wave(phase+64,33)*s,0,33):0;
 int knee=z/2+13+lift/2;
 shell(S(s*21,13+lift,z-6,14,14),S(s*19,47+h/2+lift/2,knee,15,16),jersey,4,0);
 shell(S(s*19,45+h/2+lift/2,knee,17,16),S(s*15,85+h,0,21,23),pants,4,25);
 shell(S(s*21,5+lift,z+2,17,29),S(s*21,18+lift,z-7,14,14),D,4,52);
 int e=-z*3/5;
 shell(S(s*47,91+h,e,14,17),S(s*40,130+h,9,20,24),skin,4,0);
 shell(S(s*45,100+h,e,15,19),S(s*43,115+h,e+27,12,11),W,4,0);
 shell(S(s*43,110+h,e/2,20,23),S(s*40,119+h,7,22,28),accent,4,0);
 shell(S(s*40,119+h,7,22,28),S(s*32,141+h,8,20,20),jersey,4,55);
 }
 shell(S(0,76+h,0,34,25),S(0,131+h,8,48,30),jersey,8,0);
 shell(S(0,131+h,8,48,30),S(0,146+h,12,12,12),jersey,8,52);
 shell(S(0,142+h,16,26,27),S(0,172+h,16,33,33),lid,8,16);
 shell(S(0,172+h,16,33,33),S(0,187+h,16,21,23),lid,8,44);
 shell(S(0,187+h,16,21,23),S(0,195+h,16,1,1),lid,8,76);
 trim(145+h,-11,172+h,-16,6,jersey);trim(172+h,-16,187+h,-7,6,jersey);
 trim(187+h,-7,196+h,16,6,jersey);trim(196+h,16,187+h,39,6,jersey);
 trim(187+h,39,172+h,48,6,jersey);trim(149+h,47,166+h,51,24,D);
 trim(158+h,51,163+h,52,21,C(72,201,246));
 if((p.dir&255)<55||(p.dir&255)>201){
   uniform(i,h,8);
 }
 return;}
 int lean=run?18:8;
 for(int s=-1;s<=1;s+=2){
 int z=s*stride,lift=run?limit(wave(phase+64,26)*s,0,26):0;
 int knee=z/2+14+lift/2;
 int ankle=s*21;
 shell(S(ankle,12+lift,z-7,13,13),S(s*19,47+h/2+lift/2,knee,14,15),jersey,4,0);
 shell(S(s*19,44+h/2+lift/2,knee,16,16),S(s*15,87+h,0,21,23),pants,detail?8:4,14);
 shell(S(ankle,6+lift,z,19,28),S(ankle,19+lift,z-8,11,13),D,4,50);
 if(detail)shell(S(ankle,14+lift,z-7,14,14),S(ankle,23+lift,z-4,14,14),W,4,0);
 // Elbow trails the shoulder. Hand swings up opposite the leading knee.
 int tuck=has&&s==1;
 int e=tuck?-7:-z*3/4,hand=tuck?33:e+26;
 int gy=tuck?111:91+abs1(z)/2-z/2;
 if(dive){e=38;gy=184;hand=37;}
 shell(S(s*47,98+h,e,14,14),S(s*40,128+h,lean,18,20),skin,4,0);
 shell(S(s*47,96+h,e,13,15),S(s*40,gy+h,hand,12,14),skin,4,16);
 shell(S(s*40,gy+h-6,hand,14,16),S(s*39,gy+h+10,hand+5,10,12),W,4,0);
 shell(S(s*44,110+h,e/2,17,19),S(s*38,135+h,lean,22,26),jersey,detail?8:4,24);
 shell(S(s*38,135+h,lean,22,26),S(s*30,146+h,lean,2,3),jersey,detail?8:4,72);
 if(detail)shell(S(s*44,110+h,e/2,21,23),S(s*43,116+h,e/3,22,25),accent,8,0);
 }
 shell(S(0,74+h,0,33,20),S(0,91+h,0,34,24),pants,8,0);
 shell(S(0,87+h,0,32,23),S(0,133+h,lean,49,30),jersey,8,0);
 shell(S(0,133+h,lean,49,30),S(0,145+h,lean,10,9),jersey,8,52);
 if(detail){
 trim(85+h,-22,91+h,-23,28,D);
 trim(131+h,lean-30,134+h,lean-26,20,accent);
 uniform(i,h,lean);
 }
 int a=lean+8;
 // Three curved shell sections, centre racing stripe and wraparound visor.
 shell(S(0,143+h,a,24,25),S(0,166+h,a,31,33),lid,8,0);
 shell(S(0,166+h,a,31,33),S(0,184+h,a,24,26),lid,8,30);
 shell(S(0,184+h,a,24,26),S(0,191+h,a,1,1),lid,8,77);
 trim(145+h,a-25,166+h,a-32,5,jersey);
 trim(166+h,a-32,185+h,a-26,5,jersey);
 trim(185+h,a-26,193+h,a,5,jersey);
 trim(193+h,a,185+h,a+26,5,jersey);
 trim(185+h,a+26,167+h,a+32,5,jersey);
 trim(147+h,a+31,166+h,a+35,23,D);
 trim(158+h,a+35,163+h,a+36,22,C(111,213,244));
 if(detail){
 trim(140+h,a+35,144+h,a+35,23,D);
 for(int s=-1;s<=1;s+=2){
 Q(V(s*20,141+h,a+35),V(s*23,141+h,a+35),V(s*23,159+h,a+35),V(s*20,159+h,a+35),D);
 Q(V(s*28,146+h,a+5),V(s*23,146+h,a+35),V(s*23,164+h,a+35),V(s*30,164+h,a+5),D);}
 }
 if(has){
 shell(S(38,91+h,21,1,1),S(38,104+h,21,16,26),C(105,37,14),8,0);
 shell(S(38,104+h,21,16,26),S(38,119+h,21,1,1),C(171,67,23),8,42);}
}
void draw(){
 if(mode==SELECT){n64_clear(D);n64_backdrop(0,240,C(20,95,190),D);return;}
 n64_clear(C(102,194,250));n64_backdrop(0,85,C(30,116,223),C(225,251,255));
 if(mode==TITLE){
 camx=wave(tick/2,111);camz=focusZ-362+wave(tick/2+64,22);
 n64_camera(F(camx),F(221),F(camz),0,-9*65536);
 }else if(chase){
 camx=focusX*4/5;camz=focusZ-740;
 n64_camera(F(camx),F(570),F(camz),0,-17*65536);
 }else{
 camx=focusX/2;camz=focusZ-474;
 n64_camera(F(camx),F(1290),F(camz),0,-39*65536);}
 n64_light(-65536,2*65536,-65536,149);
 stadium();field();
 for(int i=0;i<18;i++)athlete(i);
 if(air){
 origin();
 for(int j=0;j<8;j++){
 int a=j*32,b=a+32;
 n64_tri3d_nc(V(ballx,11,ballz),V(ballx+wave(a,21),11,ballz+wave(a+64,15)),V(ballx+wave(b,21),11,ballz+wave(b+64,15)),D);}
 n64_model(F(ballx),F(high),F(ballz),(target==1?-29:29)*65536);
 for(int j=0;j<8;j++){
 int a=j*32,b=a+32;
 Vec3 u=V(wave(a,19),wave(a+64,19),0),v=V(wave(b,19),wave(b+64,19),0);
 color c=j==1||j==5?W:j<4?C(174,70,29):C(111,45,13);
 n64_tri3d_nc(u,v,V(0,0,33),c);n64_tri3d_nc(u,v,V(0,0,-33),c);}
 }
}
int whistle,gain,cut,clockLeft,half,cpuScore,level,flight,used,passed;
// Dive duration is tracked alongside possession state.
int distance(int dx,int dz){
 dx=abs1(dx);dz=abs1(dz);
 return dx>dz?dx+dz*3/8:dz+dx*3/8;
}
// Tenths of a yard per second at a base stride of 35.
static const int rates[]={19,30,40};
static int tempo=1,travelTicks;
static void changeTempo(int buttons){
 int turn=!!(buttons&PAD_RIGHT)-!!(buttons&PAD_LEFT);
 tempo=limit(tempo+turn,0,2);
}
void center(int x,int y,const char *s,color c);
static void tempoBar(int y){
 R(71,y,178,19,D);
 center(160,y+5,tempo==0?"LEFT  SLOW  RIGHT":tempo==1?"LEFT  MEDIUM  RIGHT":"LEFT  FAST  RIGHT",Y);
}
// Distribute fractional steps over time so difficulty differences survive.
static int strideStep(int base){
 int phase=(play-1)%70;
 return ((phase+1)*base*rates[tempo]+35)/70-(phase*base*rates[tempo]+35)/70;
}
void pursue(Player *p,int x,int z,int speed){
 speed=strideStep(speed);
 int dx=x-p->x,dz=z-p->z,d=distance(dx,dz);
 if(d<=speed)return;
 p->x+=(dx*speed+(dx<0?-d/2:d/2))/d;
 p->z+=(dz*speed+(dz<0?-d/2:d/2))/d;
 p->dir=(dz<0?128:0)+(dz<0?-1:1)*dx*58/d;
}
void formation(){
 int xs[]={0,-315,315,-110,110,-145,145,-620,620,0,-760,760,-345,345,-330,330,-285,285};
 int zs[]={-235,-290,-290,0,0,131,131,495,495,1440,-12,-12,0,0,167,167,950,950};
 for(int i=0;i<18;i++){
 int s=xs[i]<0?-1:1;
 if(i==9)xs[i]=((down+half)%3-1)*265;
 if(kicking){
 int lanes[]={0,-210,210,-145,145,-195,195,-635,635,0,-500,500,-440,440,-395,395,-775,775};
 xs[i]=lanes[i];
 if(offense(i))zs[i]=i==0?0:i<3?210:i<5?470:i<12?350:670;
 else zs[i]=i==9?2430:i<7?1440:i<9?1660:i<16?1950:2170;
 }else if(!offense(i)&&i!=9)xs[i]+=s*((down+(two?1:level)+i)%3-1)*47;
 man[i]=(Player){xs[i],spot+zs[i],offense(i)?0:128,0};}
 travelTicks=0;lastTap=-20;wait=0;play=air=carrier=evade=passed=used=dash=0;stamina=95;
 choice=kicking?5:7;focusX=0;focusZ=man[0].z;
}
void possession(int at,int defense,int ko){
 tryPoint=0;defending=defense;kicking=ko;spot=limit(at,400,9700);line=limit(spot+1000,0,GOAL);
 down=1;formation();mode=READY;
}
void newHalf(){
 clockLeft=1800;possession(1450,half==2,1);
}
void finish(int why){
 if(mode!=LIVE)return;
 int at=limit(man[carrier].z,100,GOAL);
 gain=(at-spot)/100;
 if(at==GOAL&&why!=PICK){why=TD;if(defending)cpuScore+=6;else points+=6;}
 else if(why==PICK)spot=at;
 else{
 spot=at;
 if(kicking){why=RETURN;down=1;line=limit(spot+1000,0,GOAL);}
 else if(spot>=line){down=1;line=limit(spot+1000,0,GOAL);why=FIRST;}
 else if(down==4)why=LOST;
 else down++;}
 notice=why;mode=DEAD;wait=0;whistle=4500;
}
void prepareKick(int conversion){
 mode=AIM;tryPoint=conversion;aim=0;wait=0;kicking=0;
 if(conversion)spot=9650;
 formation();mode=AIM;
}
void kickStep(int p,int hit,int ai){
 if(mode==AIM){
  wait++;
  if(!ai)aim=limit(aim+((!!(p&PAD_RIGHT)-!!(p&PAD_LEFT))*35),-600,600);
  if(ai&&wait==14)aim=wave(tick,tryPoint?306:360)-wave(wait*5,tryPoint?345:420);
  if((ai&&wait>=14)||(!ai&&(hit&PAD_A))){
   kickX=aim+wave(wait*5,tryPoint?345:420);
   kickStart=spot-235;
   kickEnd=limit(kickStart+4350,0,10550);
   mode=FLY;air=flight=28;ballz=kickStart;high=90;ballx=0;
  }
  return;
 }
 int t=28-(--air);
 ballz=kickStart+(kickEnd-kickStart)*t/28;
 ballx=kickX*t/28;high=90+13*t+3*t*(28-t);
 focusZ=ballz;focusX=ballx;
 if(air)return;
 int good=kickEnd==10550&&abs1(kickX)<300;
 if(good){if(defending)cpuScore+=tryPoint?1:3;else points+=tryPoint?1:3;}
 notice=tryPoint?(good?XP:MISS):good?FG:kickEnd>=GOAL?MISS:PUNT;
 if(notice==PUNT)spot=kickEnd;
 mode=DEAD;whistle=5000;wait=0;
}
void toss(int to,int frames){
 target=to;air=flight=frames;ballx=man[carrier].x;ballz=man[carrier].z;
}
void update(int p,int hit){
 int ai=defending&&!two;
 int dp=defending?p:pad2,dh=defending?hit:hit2;
 if((hit|hit2)&PAD_R)chase=!chase;
 if(mode==SELECT){
  int turn=!!(hit&(PAD_DOWN|PAD_RIGHT))-!!(hit&(PAD_UP|PAD_LEFT));
  if(turn){level=(level+turn+5)%5;chime=1100;}
  if(hit&PAD_B)mode=TITLE;
  else if(hit&(PAD_START|PAD_A)){points=cpuScore=0;half=1;newHalf();}
  return;
 }
 if(mode==TITLE||mode==OVER){
  changeTempo(hit);
  if(hit&PAD_L)two=!two;
  if(hit&PAD_START){
   if(!two&&mode==TITLE){mode=SELECT;chime=1100;}
   else{points=cpuScore=0;half=1;newHalf();}
  }
  return;
 }
 if(defending&&two){p=pad2;hit=hit2;}
 if(mode==DEAD){
 wait++;
 if(wait>29||(wait>4&&((hit|dh)&(PAD_A|PAD_START)))){
 if(notice==TD)prepareKick(1);
 else if(!clockLeft){if(half==2)mode=OVER;else{half++;newHalf();}}
 else if(notice==XP||notice==FG||(notice==MISS&&tryPoint))possession(1450,!defending,1);
 else if(notice==LOST||notice==PICK||notice==MISS||notice==PUNT)possession(GOAL-spot,!defending,0);
 else{kicking=0;formation();mode=READY;}}
 return;}
 if(mode==READY){
 wait++;
 if(!kicking){man[10].x=wave(64-wait,860);man[10].z=spot-103;}
 if(defending||two){
  if(dh&PAD_A)choice=8;
  if(dh&PAD_B)choice=7;
 }
 if(!kicking&&((!ai&&(hit&PAD_A)&&(p&PAD_DOWN))||(ai&&down==4&&line-spot>300&&wait>=16))){
  prepareKick(0);return;}
 if((ai&&(wait>=50||(dh&(PAD_A|PAD_B))))||(!ai&&hit&PAD_A)||(kicking&&wait>=22)){
 mode=LIVE;
 if(kicking){air=flight=26;target=0;ballz=spot+2100;ballx=0;high=155;}
 }return;}
 if((hit|dh)&PAD_START)paused=!paused;
 if(paused){changeTempo(hit|dh);return;}
 if(mode==AIM||mode==FLY){kickStep(p,hit,ai);return;}
 play++;
 int prevTravel=travelTicks;travelTicks+=rates[tempo];
 int dir=!!(p&PAD_RIGHT)-!!(p&PAD_LEFT);
 int y=!!(p&PAD_UP)-!!(p&PAD_DOWN);
 Player *q=&man[carrier];
 if(!air&&clockLeft>0&&play%5==0)clockLeft--;
 if(!clockLeft&&travelTicks>14440){finish(STOP);return;}
 if(defending||two){
 if((dh&(PAD_A|PAD_B))&&!dash)dash=13;
 if(dash)dash--;
 Player *u=&man[choice];
 int dx=!!(dp&PAD_RIGHT)-!!(dp&PAD_LEFT);
 int dy=!!(dp&PAD_UP)-!!(dp&PAD_DOWN);
 if(!u->stun){
 int v=dash>7?32:dash?4:strideStep(31);
 if(dx&&dy)v=(v*181+128)>>8;
 if(dx||dy){u->x=limit(u->x+dx*v,-1360,1360);u->z=limit(u->z+dy*v,0,10600);
 u->dir=dy?(dy>0?0:128)+(dy>0?dx:-dx)*32:dx*64;}}
 }
 if(ai){
 dir=travelTicks<2242?(down%2?1:-1):q->x>600?-1:q->x< -600?1:0;
 y=1;}
 if(!kicking&&!air&&!passed&&q->z<=spot){
 if((!ai&&(hit&PAD_B)&&dir&&!used)||(ai&&prevTravel<152&&travelTicks>=152&&down%2==0)){
 toss(dir<0?1:2,7);used=1;}
 else if((!ai&&(hit&PAD_A))||(ai&&prevTravel<342&&travelTicks>=342&&down%2)){
 toss(10,14);passed=1;}
 }
 if(evade)evade--;
 if(!air){
 if(!ai&&(hit&(PAD_LEFT|PAD_RIGHT|PAD_UP|PAD_DOWN))){
 if(play-lastTap<=5&&stamina>=24&&!evade){
 cut=dir;evade=6;stamina-=24;}
 lastTap=play;}
 // Treat diagonal input as a direction, not two additive velocities.
 int pace=strideStep(ai?30+level*2:35);
 int dx=dir*pace,dz=y<0?-strideStep(17):y*pace;
 if(dir&&y){
  dx=dir*(y<0?strideStep(10):(pace*3+2)/5);
  dz=y<0?-strideStep(14):(pace*4+2)/5;
 }
 if(evade&&cut){dx=cut*strideStep(48);dz=dz*2/3;}
 q->x+=dx;
 if(dx||dz)q->dir=dz<0?128-dir*32:dz?dir*26:dir*64;
 q->z=limit(q->z+dz,spot-450,GOAL);
 if(q->z>=GOAL){finish(TD);return;}
 if(abs1(q->x)>1370){finish(OUT);return;}
 }
 for(int i=1;i<=2;i++)if(i!=carrier){
 Player *r=&man[i];
 if(kicking&&air)continue;
 if(!kicking&&!passed&&q->z<=spot){
 r->x=limit(r->x+(i==1?-1:1)*strideStep(12),-980,980);
 if(!air)r->z=q->z-74;
 }else pursue(r,q->x+(i==1?-220:220),q->z+220,27);}
 for(int i=10;i<=11;i++)if(i!=carrier){
 Player *r=&man[i];r->z=limit(r->z+strideStep(28),0,GOAL);
 if(i==11)r->x=limit(r->x-strideStep(10),-1080,1080);}
 for(int j=0;j<4;j++){
 int i=j<2?j+3:j+10;
 Player *b=&man[i],*d=&man[i+2];
 if(travelTicks<2375||(kicking&&travelTicks<2736)){
 pursue(b,d->x,d->z,22);
 if(distance(b->x-d->x,b->z-d->z)<117&&(!(defending||two)||i+2!=choice)){
 d->stun=4;d->z+=strideStep(4);b->z=d->z-93;}}
 else pursue(b,q->x+(j%2?185:-185),q->z+115,21);}
 if(air){
 Player *r=&man[target];
 ballx+=(r->x-ballx)/air;ballz+=(r->z-ballz)/air;
 high=133+air*(flight-air)*(kicking?2:passed?5:3);air--;
 if(!air){carrier=target;q=r;
 if(!kicking)for(int i=5;i<18;i++)if(!offense(i)&&distance(q->x-man[i].x,q->z-man[i].z)<59){finish(PICK);return;}
 if(q->z>=GOAL){finish(TD);return;}}}
 focusX=air?ballx:q->x;focusZ=air?ballz:q->z;
 if(kicking&&air)focusZ=spot+(ballz-spot)*2/5;
 for(int i=5;i<18;i++){
 if(offense(i))continue;
 Player *d=&man[i];if(d->stun){d->stun--;continue;}
 int ahead=d->z-focusZ;
 if(i==9&&(!(defending||two)||choice!=i)&&ahead>1030+(two?1:level)*45)continue;
 int speed=(i<7?21:17)+(two?2:defending?-3:level*2);
 if(ahead<0)speed+=3;
 if(!(defending||two)||i!=choice){
 if(kicking&&play<28)d->z-=strideStep(14);
 else if(i>=16&&ahead>590)pursue(d,focusX/2+(i==16?-430:430),focusZ+580,12);
 else pursue(d,focusX,focusZ+(ahead>230?140:0),speed);}
 if(!air&&distance(d->x-q->x,d->z-q->z)<((defending||two)&&i==choice&&dash>7?156:84)){
 if(evade){d->stun=990/rates[tempo];continue;}
 q->stun=1;finish(STOP);return;}
 }
}
void pair(int x,int y,int n,color c){
 if(n<10){text(x,y,"0",c);x+=8;}n64_number(x,y,n,c);
}
void center(int x,int y,const char *s,color c){text(x-n64_text_width(s)/2,y,s,c);}
void prompt(int x,int y,const char *key,const char *desc,color c){
 int w=n64_text_width(key)+8;
 R(x,y,w,15,c);text(x+4,y+3,key,D);text(x+w+5,y+3,desc,W);
}
void hud(){
 if(mode==SELECT){
  R(36,15,248,209,D);R(36,15,248,3,Y);
  display_text(66,25,2,2,"PICK A RIVAL",W);
  for(int i=0;i<5;i++){
   int y=53+i*27,active=level==i;
   R(45,y,230,23,active?Y:C(23,42,75));
   R(45,y,4,23,active?O:B);
   n64_number(56,y+7,i+1,active?D:Y);
   text(76,y+7,rivals[i],active?D:W);
   for(int j=0;j<5;j++){
    R(238+6*j,y+15-2*j,4,4+2*j,j<=i?(active?D:O):C(57,76,99));}
  }
  prompt(56,197,"B","BACK",W);prompt(151,197,"START","PLAY",Y);
  return;
 }

 if(mode==TITLE){
 R(23,19,274,58,D);
 R(23,19,274,3,Y);R(23,74,274,3,O);
 for(int i=0;i<3;i++){
 int x=30+i*7;
 n64_tri2d(x,55,x+8,28,x+13,28,i==2?W:B);
 n64_tri2d(320-x,28,312-x,55,307-x,55,i==2?W:O);}
 display_text(62,30,2,3,"GRIDIRON",C(26,76,156));
 display_text(62,27,2,3,"GRIDIRON",W);
 display_text(191,30,2,3,"RUSH",C(211,60,8));
 display_text(191,27,2,3,"RUSH",Y);
 center(160,61,"9 ON 9   ARCADE FOOTBALL",W);
 tempoBar(185);
 R(15,207,290,23,D);
 prompt(21,211,"L",two?"2 PLAYERS":"1 PLAYER",Y);
 if(!two)center(151,214,"VS CPU",Y);
 else center(151,214,"VS",Y);
 prompt(203,211,"START",two?"PLAY":"NEXT",Y);return;}
 R(8,8,304,21,D);
 R(9,9,58,18,C(17,76,195));text(13,14,two?"P1":"YOU",W);pair(46,14,points,W);
 R(68,9,59,18,C(213,48,13));text(72,14,two?"P2":"CPU",W);pair(104,14,cpuScore,W);
 text(133,14,"H",W);n64_number(141,14,half,Y);
 pair(156,14,clockLeft/60,W);text(173,14,":",W);pair(177,14,clockLeft%60,W);
 R(199,12,1,13,C(105,126,160));
 if(mode==DEAD&&(notice==PUNT||notice==PICK||notice==LOST||notice==FG||notice==XP||notice==MISS||notice==TD))center(255,14,"PLAY OVER",Y);
 else if(mode==AIM||mode==FLY)center(255,14,tryPoint?"EXTRA POINT":"KICK",Y);
 else if(kicking)center(255,14,"KICKOFF",Y);
 else{text(206,14,"DOWN",W);n64_number(243,14,down,Y);text(260,14,"TO",W);
 n64_number(283,14,limit((line-spot+99)/100,0,99),Y);}
 R(8,29,304,5,D);R(9,29,10,4,defending?O:B);R(301,29,10,4,defending?B:O);
 for(int i=1;i<10;i++)R(19+i*28,30,1,2,W);
 int mark=20+limit(focusZ,0,GOAL)*280/GOAL;
 R(mark-2,28,5,6,Y);
 if(mode==READY){
 if(kicking&&!two){R(81,40,158,16,D);center(160,44,rivals[level],Y);}
 R(24,207,272,22,D);
 if(defending&&!two)center(160,213,"A OR B   CHOOSE DEFENDER",Y);
 else if(kicking)center(160,213,"GET READY TO RETURN",Y);
 else{prompt(34,210,"A","SNAP",Y);prompt(105,210,"DOWN+A","KICK",Y);prompt(218,210,"R","VIEW",W);}}
 if(mode==LIVE){
 R(10,209,94,19,D);
 if(!defending||two){text(16,214,"EVADE",W);R(61,216,37,5,C(43,61,80));R(61,216,stamina*37/95,5,stamina>27?Y:O);}
 else center(57,214,"DEFENSE",Y);
 R(153,209,157,19,D);
 if(defending&&!two)center(231,214,"A OR B   DIVE",W);
 else if(air)center(231,214,kicking?"KICK RETURN":"PASS IN AIR",Y);
 else if(!kicking&&!passed&&man[carrier].z<=spot){
 prompt(160,211,"A","PASS",Y);prompt(232,211,"B","PITCH",Y);}
 else center(231,214,"TAP PAD TO DODGE",W);}
 if(mode==AIM){
 R(54,166,212,60,D);
 center(160,173,tryPoint?"EXTRA POINT":spot>=6435?"FIELD GOAL":"PUNT",W);
 R(71,191,178,7,C(83,97,124));R(133,191,55,7,C(23,189,107));
 R(159+(aim+wave(wait*5,tryPoint?345:420))/12,187,3,15,Y);
 center(160,209,defending&&!two?"CPU KICK":"STEER   A KICK",W);}
 if(paused){R(120,90,80,22,D);center(160,97,"PAUSED",Y);tempoBar(112);}
 if(mode==DEAD||mode==OVER){
 const char *events[]={"TACKLED","FIRST DOWN","TOUCHDOWN","TURNOVER","INTERCEPTED","OUT OF BOUNDS","RETURN","EXTRA POINT","FIELD GOAL","NO GOOD","PUNT"};
 const char *s=mode==OVER?(points==cpuScore?"DRAW":two?(points>cpuScore?"P1 WINS":"P2 WINS"):points>cpuScore?"VICTORY":"DEFEAT"):events[notice];
 R(42,64,236,52,D);R(42,64,236,3,notice==TD?Y:O);
 n64_text_big(158-n64_text_width(s),73,2,s,W);
 if(mode==OVER)center(160,99,"START TO PLAY AGAIN",Y);
 else if(notice==TD)center(160,99,"6 POINTS",Y);
 else if(notice==FG||notice==XP)center(160,99,notice==FG?"3 POINTS":"1 POINT",Y);
 else if(!clockLeft)center(160,99,"HALF OVER",Y);
 else if(notice==PICK||notice==LOST||notice==PUNT||notice==MISS)center(160,99,"DRIVE OVER",Y);
 else{ text(111,99,gain<0?"LOSS":"GAIN",Y);n64_number(152,99,abs1(gain),W);text(177,99,"YDS",W);}}}
#define AI ((volatile unsigned*)0xa4500000)
extern const unsigned char anthem[];
extern const short decode[];
unsigned buf,sample,noise=42;
static int volume=225;
void sound(){
 if(AI[3]&0x80000000u)return;
 unsigned addr=0x390000+buf*8192;buf^=1;
 volatile unsigned *out=(volatile unsigned*)(0xa0000000u+addr);
 int goal=paused?46:(mode==TITLE||mode==SELECT)?225:mode==LIVE?158:184;
 for(int j=0;j<1536;j++){
  if(!(j&7))volume+=(goal>volume)-(goal<volume);
  int v=decode[anthem[sample]]*volume>>8;
  if(++sample==720000)sample=0;
  noise=noise*1664525u+1013904223u;
  int crowd=((int)(noise>>24)-128)*(mode==DEAD&&notice==TD?18:2);
  if(whistle){v+=wave(sample*29,whistle);whistle--;}
  if(chime){v+=wave(chime*(level+10),chime*2);chime--;}
  out[j]=((unsigned)(v+crowd)<<16)|((v+crowd/2)&65535);
 }
 AI[0]=addr;AI[1]=6144;
}
// R4300 Count is half the CPU clock. A romdev buffer swap presents one
// additional host frame beyond the VIs that elapse on the emulated clock.
#define COUNT_PER_VI 781250u
#define STEP_COUNTS (3u*COUNT_PER_VI)
static unsigned counter(void){
 unsigned n;
 __asm__ volatile("mfc0 %0,$9":"=r"(n));
 return n;
}
static unsigned previousCount,accumulator;
static int simulationSteps(void){
 unsigned now=counter(),elapsed=now-previousCount;
 previousCount=now;
 if(elapsed>STEP_COUNTS*4)elapsed=STEP_COUNTS*4;
 accumulator+=elapsed+COUNT_PER_VI;
 unsigned n=accumulator/STEP_COUNTS;
 accumulator-=n*STEP_COUNTS;
 return n;
}
void simulate(int pad,int press){
 int x[18],z[18];
 for(int i=0;i<18;i++){x[i]=man[i].x;z[i]=man[i].z;}
 if(!paused)tick++;
 update(pad,press);
 if(paused)return;
 for(int i=0;i<18;i++){
  int moved=distance(x[i]-man[i].x,z[i]-man[i].z);
  if(moved>80)moved=0;
  speed[i]=moved;
  gait[i]=(gait[i]+moved*4/5)&255;
 }
}
int main(){
 n64_init();textures();half=1;clockLeft=1800;possession(6500,0,0);mode=TITLE;
 AI[4]=3045;AI[5]=15;AI[2]=1;
 int pending=0,pending2=0;previousCount=counter();
 for(;;){
  int pad=n64_pad();pad2=second_pad;
  pending|=pad&~old;pending2|=pad2&~old2;old=pad;old2=pad2;
  int steps=simulationSteps();
  for(int j=0;j<steps;j++){
   hit2=pending2;simulate(pad,pending);
   pending=pending2=0;
  }
  sound();draw();hud();n64_flip();sound();
 }
}
