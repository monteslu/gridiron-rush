#include <string.h>
#include <snes.h>
extern u8 song[];
static void bootAudio(void){
 u16 i=65535;
 while(REG_APU0001!=0xbbaa)if(!--i)return;
 REG_APU0203=512;REG_APU01=1;REG_APU00=204;
 while(REG_APU00!=204){}
 for(i=0;i<SONGSIZE;i++){
  REG_APU01=song[i];REG_APU00=(u8)i;
  while(REG_APU00!=(u8)i){}
 }
 REG_APU0203=512;REG_APU01=0;REG_APU00=(u8)(i+2);
 while(REG_APU00!=(u8)(i+2)){}
 REG_APU00=0;
}
#define GOAL 10000
int abs1(int a){return a<0?-a:a;}
int limit(int v,int a,int b){return v<a?a:v>b?b:v;}
int wave(int n,int s){n&=255;if(n>192)n-=256;else if(n>64)n=128-n;return n*(s/4)/16;}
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
static int chime;
int whistle,gain,cut,clockLeft,half,cpuScore,level,flight,used,passed;
// Dive duration is tracked alongside possession state.
int distance(int dx,int dz){
 dx=abs1(dx);dz=abs1(dz);
 return dx>dz?dx+dz*3/8:dz+dx*3/8;
}
// Tenths of a yard per second at a base stride of 35.
static const int rates[]={19,30,40};
static int tempo=1;
static unsigned travelTicks;
static void changeTempo(int buttons){
 int turn=!!(buttons&KEY_RIGHT)-!!(buttons&KEY_LEFT);
 tempo=limit(tempo+turn,0,2);
}
static u8 steps[150];
static int strideStep(int base){
 if(base==35&&tempo==0)return 9+(play&1);
 return steps[tempo*50+base];
}
void pursue(Player *p,int x,int z,int speed){
 int dx=x-p->x,dz=z-p->z;
 int ax=dx<0?-dx:dx,az=dz<0?-dz:dz,v=strideStep(speed),w=v;
 if(ax<v&&az<v)return;
 if(ax>az*2){w=az*4<ax?0:v>>1;p->dir=dx<0?-64:64;}
 else{
  p->dir=dz<0?128:0;
  if(az>ax*2)v=ax*4<az?0:v>>1;
  else w=v=(v*3+2)>>2;
 }
 p->x+=dx<0?-v:v;p->z+=dz<0?-w:w;
}
void formation(){int i;
 int xs[18]={0,-315,315,-110,110,-145,145,-620,620,0,-760,760,-345,345,-330,330,-285,285};
 int zs[18]={-235,-290,-290,0,0,131,131,495,495,1440,-12,-12,0,0,167,167,950,950};
 for(i=0;i<18;i++){
 int s=xs[i]<0?-1:1;
 if(i==9)xs[i]=((down+half)%3-1)*265;
 if(kicking){
 int lanes[18]={0,-210,210,-145,145,-195,195,-635,635,0,-500,500,-440,440,-395,395,-775,775};
 xs[i]=lanes[i];
 if(offense(i))zs[i]=i==0?0:i<3?210:i<5?470:i<12?350:670;
 else zs[i]=i==9?2430:i<7?1440:i<9?1660:i<16?1950:2170;
 }else if(!offense(i)&&i!=9)xs[i]+=s*((down+(two?1:level)+i)%3-1)*47;
 man[i].x=xs[i];man[i].z=spot+zs[i];man[i].dir=offense(i)?0:128;man[i].stun=0;}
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
 notice=why;mode=DEAD;wait=0;whistle=4500;REG_APU00=(u8)tick;
}
void prepareKick(int conversion){
 mode=AIM;tryPoint=conversion;aim=0;wait=0;kicking=0;
 if(conversion)spot=9650;
 formation();mode=AIM;
}
void kickStep(int p,int hit,int ai){
 if(mode==AIM){
  wait++;
  if(!ai)aim=limit(aim+((!!(p&KEY_RIGHT)-!!(p&KEY_LEFT))*35),-600,600);
  if(ai&&wait==14)aim=wave(tick,tryPoint?306:360)-wave(wait*5,tryPoint?345:420);
  if((ai&&wait>=14)||(!ai&&(hit&KEY_A))){
   kickX=aim+wave(wait*5,tryPoint?345:420);
   kickStart=spot-235;
   kickEnd=limit(kickStart+4350,0,10550);
   mode=FLY;air=flight=28;ballz=kickStart;high=90;ballx=0;
  }
  return;
 }
 int t=28-(--air);
 ballz=kickStart+(kickEnd-kickStart)/28*t;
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
void update(int p,int hit){int i,j;
 int ai=defending&&!two;
 int dp=defending?p:pad2,dh=defending?hit:hit2;

 if(mode==SELECT){
  int turn=!!(hit&(KEY_DOWN|KEY_RIGHT))-!!(hit&(KEY_UP|KEY_LEFT));
  if(turn){level=(level+turn+5)%5;chime=1100;}
  if(hit&KEY_B)mode=TITLE;
  else if(hit&(KEY_START|KEY_A)){points=cpuScore=0;half=1;newHalf();}
  return;
 }
 if(mode==TITLE||mode==OVER){
  changeTempo(hit);
  if(hit&KEY_SELECT)two=!two;
  if(hit&KEY_START){
   if(!two&&mode==TITLE){mode=SELECT;chime=1100;}
   else{points=cpuScore=0;half=1;newHalf();}
  }
  return;
 }
 if(defending&&two){p=pad2;hit=hit2;}
 if(mode==DEAD){
 wait++;
 if(wait>29||(wait>4&&((hit|dh)&(KEY_A|KEY_START)))){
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
  if(dh&KEY_A)choice=8;
  if(dh&KEY_B)choice=7;
 }
 if(!kicking&&((!ai&&(hit&KEY_A)&&(p&KEY_DOWN))||(ai&&down==4&&line-spot>300&&wait>=16))){
  prepareKick(0);return;}
 if((ai&&(wait>=50||(dh&(KEY_A|KEY_B))))||(!ai&&hit&KEY_A)||(kicking&&wait>=22)){
 mode=LIVE;
 if(kicking){air=flight=26;target=0;ballz=spot+2100;ballx=0;high=155;}
 }return;}
 if((hit|dh)&KEY_START)paused=!paused;
 if(paused){changeTempo(hit|dh);return;}
 if(mode==AIM||mode==FLY){kickStep(p,hit,ai);return;}
 play++;
 unsigned prevTravel=travelTicks;if(travelTicks<30000)travelTicks+=rates[tempo];
 int dir=!!(p&KEY_RIGHT)-!!(p&KEY_LEFT);
 int y=!!(p&KEY_UP)-!!(p&KEY_DOWN);
 Player *q=&man[carrier];
 if(!air&&clockLeft>0&&play%5==0)clockLeft--;
 if(!clockLeft&&travelTicks>14440){finish(STOP);return;}
 if(defending||two){
 if((dh&(KEY_A|KEY_B))&&!dash)dash=13;
 if(dash)dash--;
 Player *u=&man[choice];
 int dx=!!(dp&KEY_RIGHT)-!!(dp&KEY_LEFT);
 int dy=!!(dp&KEY_UP)-!!(dp&KEY_DOWN);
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
 if((!ai&&(hit&KEY_B)&&dir&&!used)||(ai&&prevTravel<152&&travelTicks>=152&&down%2==0)){
 toss(dir<0?1:2,7);used=1;}
 else if((!ai&&(hit&KEY_A))||(ai&&prevTravel<342&&travelTicks>=342&&down%2)){
 toss(10,14);passed=1;}
 }
 if(evade)evade--;
 if(!air){
 if(!ai&&(hit&(KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN))){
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
 for(i=1;i<=2;i++)if(i!=carrier){
 Player *r=&man[i];
 if(kicking&&air)continue;
 if(!kicking&&!passed&&q->z<=spot){
 r->x=limit(r->x+(i==1?-1:1)*strideStep(12),-980,980);
 if(!air)r->z=q->z-74;
 }else pursue(r,q->x+(i==1?-220:220),q->z+220,27);}
 for(i=10;i<=11;i++)if(i!=carrier){
 Player *r=&man[i];r->z=limit(r->z+strideStep(28),0,GOAL);
 if(i==11)r->x=limit(r->x-strideStep(10),-1080,1080);}
 for(j=0;j<4;j++){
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
 if(!kicking)for(i=5;i<18;i++)if(!offense(i)&&distance(q->x-man[i].x,q->z-man[i].z)<59){finish(PICK);return;}
 if(q->z>=GOAL){finish(TD);return;}}}
 focusX=air?ballx:q->x;focusZ=air?ballz:q->z;
 if(kicking&&air)focusZ=spot+(ballz-spot)*2/5;
 for(i=5;i<18;i++){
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
extern u8 art[],grass[],logo[],players[],colors[];
static u16 hud[1024],scroll,baseRow,slot;
static char *opponents[]={"HIGH SCHOOL","COLLEGE","PROFESSIONAL","PLAYOFF","CHAMPIONS"};
static char *results[]={"TACKLED","FIRST DOWN","TOUCHDOWN","TURNOVER","INTERCEPTION","OUT OF BOUNDS","KICK RETURN","EXTRA POINT","FIELD GOAL","NO GOOD","PUNT"};
static char *speeds[]={"SLOW","MEDIUM","FAST"};
void msg(int x,int y,char *s,int c){
 int a=y*32+x;
 while(*s)hud[a++]=FONT-32+*s+++(8192+(c<<10));
}
void mid(int y,char *s,int c){
 int n=0;while(s[n])n++;
 msg((26-n)/2,y,s,c);
}
void num(int x,int y,int v,int c){
 int a=y*32+x;
 v=abs1(v)%100;
 hud[a]=FONT+16+v/10+(8192+(c<<10));
 hud[a+1]=FONT+16+v%10+(8192+(c<<10));
}
void panel(int start,int end){
 int i;
 for(i=start*32+2;i<end*32;i++)if((i&31)>=2&&(i&31)<24)hud[i]=FONT+10240;
}
extern u8 board[];
void big(int x,int y,int v,int color){
 int offset=LARGEBASE+8192+(color<<10);
 int at=y*32+x;
 int t=offset+2*(v/10%10);
 hud[at]=t;hud[at+32]=t+1;
 t=offset+2*(v%10);
 hud[at+1]=t;hud[at+33]=t+1;
}
void readout(){
 big(26,10,clockLeft/60,3);big(29,10,clockLeft%60,3);
 big(28,21,limit(focusZ/100,0,99),2);
}
static int prevMode,prevPause,prevAir,prevTempo;
void display(){
 if((mode==DEAD||mode==READY||mode==OVER)&&prevMode==mode)return;
 if(mode==LIVE&&prevMode==LIVE&&prevPause==paused&&prevTempo==tempo&&prevAir==!!air){
  if(!paused&&play%5==0){
   readout();
  }
  return;
 }
 prevMode=mode;prevPause=paused;prevAir=!!air;prevTempo=tempo;
 int i;
 if(mode==TITLE)memset(hud,0,1792);
 if(mode==TITLE){
 msg(5,19,"SELECT",4);msg(15,19,two?"2 PLAYERS":"1 PLAYER",2);
 if(two)msg(15,21,"PLAYER TWO",3);else msg(15,21,opponents[level],3);
 msg(15,23,speeds[tempo],2);
 msg(5,21,"^_ RIVAL",4);msg(5,23,"<> PACE",4);
 msg(10,25,"PRESS START",3);return;}
 memcpy(hud,board,1792);
 if(two){msg(27,0," P1 ",2);msg(27,4," P2 ",2);msg(27,1,"    ",2);msg(27,5,"    ",2);}
 big(28,2,points,2);big(28,6,cpuScore,2);
 if(half==2)msg(26,8,"HALF 2",3);
 readout();
 hud[348]=LARGEBASE+20+11264;hud[380]=LARGEBASE+21+11264;
 msg(26,12,defending?" DEF  ":" OFF  ",defending?5:4);
 big(28,15,down,2);big(28,18,(line-spot+99)/100,3);
 msg(26,23,kicking?"RETURN":air?"FLIGHT":mode==READY?"READY ":" LIVE ",6);
 msg(26,26,speeds[tempo],4);
 if(mode==READY){panel(24,27);mid(25,defending&&!two?"B LEFT   A RIGHT":kicking?"A  RETURN":"A SNAP   DOWN+A KICK",3);}
 if(mode==DEAD||mode==OVER){
 panel(8,13);
 if(mode==OVER)mid(9,points==cpuScore?"DRAW":points>cpuScore?"BLUE WINS":"RED WINS",3);else mid(9,results[notice],3);
 mid(11,mode==OVER?"START TO REPLAY":"A  CONTINUE",2);}
 if(mode==AIM){panel(6,11);mid(7,tryPoint?"EXTRA POINT":spot>=6435?"FIELD GOAL":"PUNT",3);
 mid(9,"----=====----",6);msg(13+(aim+wave(wait*5,tryPoint?345:420))/110,9,"I",3);}
 if(paused){panel(9,15);mid(10,"PAUSED",3);mid(12,speeds[tempo],2);mid(13,"LEFT RIGHT  PACE",4);}
}
void sprite(int x,int y,int id,int pal,int flip,int pri){
 int t=(id&7)*2+(id>>3)*32;
 if(y< -15||y>=224)return;
 oamMemory[slot]=x-8;oamMemory[slot+1]=y;
 oamMemory[slot+2]=t;oamMemory[slot+3]=32+(pal<<1)+(flip?64:0);slot+=4;
}
extern u16 zmap[];
int screenY(int z){return 960-zmap[limit(z,0,14000)>>2]-scroll;}
void draw(){
 int i,y,x,dir,k,blue,frame;
 static int lastX[18],lastZ[18];
 Player *a;
 slot=0;
 if(mode==TITLE){scroll=0;baseRow=0;}
 else{
 scroll=limit(960-zmap[limit(focusZ,0,14000)>>2]-155,0,896);
 baseRow=(scroll>>3)*64;
 if((!defending||two)&&!air)sprite(104+(man[carrier].x>>4),screenY(man[carrier].z)-36,14,0,0,3);
 if(defending||two)sprite(104+(man[choice].x>>4),screenY(man[choice].z)-36,14,0,0,3);
 if(air)sprite(104+(ballx>>4),screenY(ballz)-high/18-10,13,0,0,3);
 else sprite(110+(man[carrier].x>>4),screenY(man[carrier].z)-16,13,0,0,3);
 for(i=0;i<18;i++){
  a=&man[i];y=screenY(a->z);x=104+(a->x>>4);
  blue=offense(i)!=defending;
  frame=0;
  if((mode==LIVE||mode==READY)&&(lastX[i]!=a->x||lastZ[i]!=a->z))frame=((tick>>2)+i)&3;
  if(!paused){lastX[i]=a->x;lastZ[i]=a->z;}
  dir=a->dir;k=abs1(dir);
  if(k>180)k=256-k;
  if(k>80)frame+=4;else if(k>38)frame+=8;
  if(a->stun||(i==choice&&(two||defending)&&dash>7))frame=12;
  sprite(x,y-21,frame,!blue,dir<0||dir>128,3);
  if(frame!=12&&y>=-10&&y<229){
   oamMemory[slot]=x-8;oamMemory[slot+1]=y-5;
   oamMemory[slot+2]=96+((frame&7)<<1)+((frame&8)<<2);
   oamMemory[slot+3]=32+(!blue<<1)+((dir<0||dir>128)?64:0);slot+=4;
  }
 }
 if(!kicking){
  y=screenY(line)-8;
  for(i=0;i<12;i++)sprite(16+i*16,y,15,0,0,1);
  y=screenY(spot)-8;
  sprite(16,y,16,0,0,1);sprite(192,y,16,0,0,1);
 }}
 while(slot<216){oamMemory[slot+1]=235;slot+=4;}
}
int main(void){
 u16 p,edge,prev,i,latch=0,latch2=0;
 bootAudio();
 for(i=0;i<150;i++)steps[i]=(i%50*rates[i/50]+35)/70;
 setMode(BG_MODE1,0);
 bgSetDisable(2);
 bgSetGfxPtr(0,0);bgSetGfxPtr(1,0);
 bgSetMapPtr(0,0x6000,SC_32x32);bgSetMapPtr(1,0x6800,SC_32x32);
 oamInitGfxSet(players,5120,colors+256,64,0,0x4000,OBJ_SIZE16_L32);
 dmaCopyVram(art,0,BYTES);dmaCopyCGram(colors,0,320);
 mode=TITLE;
 for(i=0;i<216;i+=4)oamSetEx(i,OBJ_SMALL,OBJ_SHOW);
 memset(hud,0,1792);
 dmaCopyVram((u8*)hud,0x6800,2048);
 bgSetScroll(1,0,0);
 two=paused=old=old2=level=points=cpuScore=tick=0;half=1;mode=TITLE;tempo=1;clockLeft=1800;
 setScreenOn();
 prev=snes_vblank_count;
 while(1){
  p=padsCurrent(0);pad2=padsCurrent(1);
  edge=latch;hit2=latch2;latch=latch2=0;
  if(mode==TITLE){
   if(edge&KEY_SELECT)two=!two;
   if(edge&KEY_UP)level=level?level-1:4;
   if(edge&KEY_DOWN)level=level==4?0:level+1;
   changeTempo(edge);
   if(edge&(KEY_START|KEY_A)){half=1;points=cpuScore=0;newHalf();}
  }else if(mode==OVER){if(edge&KEY_START)mode=TITLE;}
  else update(p,edge);
  if(!paused)tick++;
  draw();display();
  do{
   WaitForVBlank();
   latch|=padsCurrent(0)&~old;latch2|=padsCurrent(1)&~old2;
   old=padsCurrent(0);old2=padsCurrent(1);
  }while((u16)(snes_vblank_count-prev)<3);
  prev=snes_vblank_count;
  bgSetScroll(0,0,scroll&7);
  if(mode==TITLE)dmaCopyVram(logo,0x6000,1792);
  else dmaCopyVram(grass+baseRow,0x6000,1856);
  dmaCopyVram((u8*)hud,0x6800,1792);
 }
 return 0;
}
