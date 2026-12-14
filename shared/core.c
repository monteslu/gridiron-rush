typedef unsigned char u8;
typedef unsigned int u16;
#define KEY_A 1
#define KEY_B 2
#define KEY_SELECT 4
#define KEY_START 8
#define KEY_RIGHT 16
#define KEY_LEFT 32
#define KEY_UP 64
#define KEY_DOWN 128
#define REG(addr) (*(volatile u8 *)(addr))
#define two 0
#define pad2 0
#define hit2 0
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
int dash,lastTap,tryPoint,aim,kickX,kickStart,kickEnd;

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

static int strideStep(int base){
 if(base==35&&tempo==0)return STEP==2?19:38;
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
void formation(void){int i;
 static const int initX[18]={0,-315,315,-110,110,-145,145,-620,620,0,-760,760,-345,345,-330,330,-285,285};
 static const int initZ[18]={-235,-290,-290,0,0,131,131,495,495,1440,-12,-12,0,0,167,167,950,950};
 for(i=0;i<18;i++){
 int xs=initX[i],zs=initZ[i];int s=xs<0?-1:1;
 if(i==9)xs=((down+half)%3-1)*265;
 if(kicking){
 static const int lanes[18]={0,-210,210,-145,145,-195,195,-635,635,0,-500,500,-440,440,-395,395,-775,775};
 xs=lanes[i];
 if(offense(i))zs=i==0?0:i<3?210:i<5?470:i<12?350:670;
 else zs=i==9?2430:i<7?1440:i<9?1660:i<16?1950:2170;
 }else if(!offense(i)&&i!=9)xs+=s*((down+(two?1:level)+i)%3-1)*47;
 man[i].x=xs;man[i].z=spot+zs;man[i].dir=offense(i)?0:128;man[i].stun=0;}
 travelTicks=0;lastTap=-20;wait=0;play=air=carrier=evade=passed=used=dash=0;stamina=95;
 choice=kicking?5:7;focusX=0;focusZ=man[0].z;
}
void possession(int at,int defense,int ko){
 tryPoint=0;defending=defense;kicking=ko;spot=limit(at,400,9700);line=limit(spot+1000,0,GOAL);
 down=1;formation();mode=READY;
}
void newHalf(void){
 clockLeft=1800;possession(1450,half==2,1);
}
void finish(int why){int at;
 if(mode!=LIVE)return;
 at=limit(man[carrier].z,100,GOAL);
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
void kickStep(int p,int hit,int ai){int t,good;
 if(mode==AIM){
  wait++;
  if(!ai)aim=limit(aim+((!!(p&KEY_RIGHT)-!!(p&KEY_LEFT))*35),-600,600);
  if(ai&&wait==14)aim=wave(tick,tryPoint?306:360)-wave(wait*5,tryPoint?345:420);
  if((ai&&wait>=14)||(!ai&&(hit&KEY_A))){
   kickX=aim+wave(wait*5,tryPoint?345:420);
   kickStart=spot-235;
   kickEnd=limit(kickStart+4350,0,10550);
   mode=FLY;air=flight=28/STEP;ballz=kickStart;high=90;ballx=0;
  }
  return;
 }
 t=28-(--air)*STEP;
 ballz=kickStart+(kickEnd-kickStart)/28*t;
 ballx=kickX*t/28;high=90+13*t+3*t*(28-t);
 focusZ=ballz;focusX=ballx;
 if(air)return;
 good=kickEnd==10550&&abs1(kickX)<300;
 if(good){if(defending)cpuScore+=tryPoint?1:3;else points+=tryPoint?1:3;}
 notice=tryPoint?(good?XP:MISS):good?FG:kickEnd>=GOAL?MISS:PUNT;
 if(notice==PUNT)spot=kickEnd;
 mode=DEAD;whistle=5000;wait=0;
}
void toss(int to,int frames){
 target=to;air=flight=(frames+STEP-1)/STEP;ballx=man[carrier].x;ballz=man[carrier].z;
}
void update(int p,int hit){int i,j,dir,y,dx,dy,dz,pace,ahead,speed; unsigned prevTravel;Player *q,*u,*d;
 int ai=defending&&!two;
 int dp=defending?p:pad2,dh=defending?hit:hit2;

 if(mode==TITLE){
  changeTempo(hit);
  if(hit&KEY_UP)level=level?level-1:4;
  if(hit&KEY_DOWN)level=level==4?0:level+1;
  if(hit&(KEY_START|KEY_A)){points=cpuScore=0;half=1;newHalf();}
  return;
 }
 if(mode==OVER){if(hit&(KEY_A|KEY_START))mode=TITLE;return;}
 if(mode==DEAD){
 wait++;
 if(wait>(STEP==2?15:29)||(wait>4&&((hit|dh)&(KEY_A|KEY_START)))){
 if(notice==TD)prepareKick(1);
 else if(!clockLeft){if(half==2)mode=OVER;else{half++;newHalf();}}
 else if(notice==XP||notice==FG||(notice==MISS&&tryPoint))possession(1450,!defending,1);
 else if(notice==LOST||notice==PICK||notice==MISS||notice==PUNT)possession(GOAL-spot,!defending,0);
 else{kicking=0;formation();mode=READY;}}
 return;}
 if(mode==READY){
 #if STEP == 4
 wait+=kicking?1:4;
#else
 wait+=2;
#endif
 if(!kicking){man[10].x=wave(64-wait,860);man[10].z=spot-103;}
 if(defending||two){
  if(dh&KEY_A)choice=8;
  if(dh&KEY_B)choice=7;
 }
 if(!kicking&&((!ai&&(hit&KEY_A)&&(p&KEY_DOWN))||(ai&&down==4&&line-spot>300&&wait>=16))){
  prepareKick(0);return;}
 if((ai&&(wait>=50||(dh&(KEY_A|KEY_B))))||(!ai&&hit&KEY_A)||(kicking&&wait>=22)){
 mode=LIVE;
 if(kicking){air=flight=(26+STEP-1)/STEP;target=0;ballz=spot+2100;ballx=0;high=155;}
 }return;}
 if((hit|dh)&KEY_START)paused=!paused;
 if(paused){changeTempo(hit|dh);return;}
 if(mode==AIM||mode==FLY){kickStep(p,hit,ai);return;}
 play++;
 prevTravel=travelTicks;if(travelTicks<30000)travelTicks+=rates[tempo]*STEP;
 dir=!!(p&KEY_RIGHT)-!!(p&KEY_LEFT);
 y=!!(p&KEY_UP)-!!(p&KEY_DOWN);
 q=&man[carrier];
 if(!air&&clockLeft>0&&(play*STEP)%5<STEP)clockLeft--;
 if(!clockLeft&&travelTicks>14440){finish(STOP);return;}
 if(defending||two){
 if((dh&(KEY_A|KEY_B))&&!dash)dash=13;
 if(dash)dash=dash>STEP?dash-STEP:0;
 u=&man[choice];
 dx=!!(dp&KEY_RIGHT)-!!(dp&KEY_LEFT);
 dy=!!(dp&KEY_UP)-!!(dp&KEY_DOWN);
 if(!u->stun){
 int v=dash>7?32*STEP:dash?4*STEP:strideStep(31);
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
 if(evade)evade=evade>STEP?evade-STEP:0;
 if(!air){
 if(!ai&&(hit&(KEY_LEFT|KEY_RIGHT|KEY_UP|KEY_DOWN))){
 if((play-lastTap)*STEP<=6&&stamina>=24&&!evade){
 cut=dir;evade=6;stamina-=24;}
 lastTap=play;}
 // Treat diagonal input as a direction, not two additive velocities.
 pace=strideStep(ai?30+level*2:35);
 dx=dir*pace;dz=y<0?-strideStep(17):y*pace;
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
 int k=j<2?j+3:j+10;
 Player *b=&man[k],*block=&man[k+2];
 if(travelTicks<2375||(kicking&&travelTicks<2736)){
 pursue(b,block->x,block->z,22);
 if(distance(b->x-block->x,b->z-block->z)<117&&(!(defending||two)||k+2!=choice)){
 block->stun=4;block->z+=strideStep(4);b->z=block->z-93;}}
 else pursue(b,q->x+(j%2?185:-185),q->z+115,21);}
 if(air){
 Player *r=&man[target];
 ballx+=(r->x-ballx)/air;ballz+=(r->z-ballz)/air;
 high=133+(air*STEP)*((flight-air)*STEP)*(kicking?2:passed?5:3);air--;
 if(!air){carrier=target;q=r;
 if(!kicking)for(i=5;i<18;i++)if(!offense(i)&&distance(q->x-man[i].x,q->z-man[i].z)<59){finish(PICK);return;}
 if(q->z>=GOAL){finish(TD);return;}}}
 focusX=air?ballx:q->x;focusZ=air?ballz:q->z;
 if(kicking&&air)focusZ=spot+(ballz-spot)*2/5;
 for(i=5;i<18;i++){
 if(offense(i))continue;
 d=&man[i];if(d->stun){d->stun--;continue;}
 ahead=d->z-focusZ;
 if(i==9&&(!(defending||two)||choice!=i)&&ahead>1030+(two?1:level)*45)continue;
 speed=(i<7?21:17)+(two?2:defending?-3:level*2);
 if(ahead<0)speed+=3;
 if(!(defending||two)||i!=choice){
 if(kicking&&play*STEP<28)d->z-=strideStep(14);
 else if(i>=16&&ahead>590)pursue(d,focusX/2+(i==16?-430:430),focusZ+580,12);
 else pursue(d,focusX,focusZ+(ahead>230?140:0),speed);}
 if(!air&&distance(d->x-q->x,d->z-q->z)<((defending||two)&&i==choice&&dash>7?156:84)){
 if(evade){d->stun=990/(STEP*rates[tempo]);continue;}
 q->stun=1;finish(STOP);return;}
 }
}
static const char *const levels[]={"HIGH SCHOOL","COLLEGE","PROFESSIONAL","PLAYOFF","CHAMPIONS"};
static const char *const speeds[]={"SLOW","MEDIUM","FAST"};
static const char *const results[]={"TACKLE","1ST DOWN","TOUCHDOWN","TURNOVER","PICK","OUT","RETURN","GOOD","FIELD GOAL","MISS","PUNT"};
static u8 phase,prevMode,lastHit;
static int view;
static int world(int z){return 768-yard[(unsigned)limit(z,0,13500)>>3];}
static void begin(void){
 mode=TITLE;half=1;paused=level=tick=old=0;prevMode=99;tempo=1;phase=lastHit=0;
}
static void run(u8 p){
 u8 edge=p&~old;
 old=p;
 if(!paused)tick++;
 update(p,edge);
 lastHit=edge;
 view=limit(world(focusZ)-100,0,760);
}
