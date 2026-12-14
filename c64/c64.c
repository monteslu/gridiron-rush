#include <string.h>
#define SCREEN ((u8*)0xc000)
#define BACK ((u8*)0xc400)
#define COL ((u8*)0xd800)
#define FONT ((u8*)0xc800)
#define SID ((volatile u8*)0xd400)
#define VIC ((volatile u8*)0xd000)
static u8 field[128][40];

/* KERNAL IRQ entry has already saved A,X,Y. No cc65 zero-page use. */
static volatile u8 songTick,fire;
static void musicIRQ(void) {
 __asm__("lda $dc00");
 __asm__("and #$10");
 __asm__("bne nofire");
 __asm__("lda $dc00");
 __asm__("eor #$ff");
 __asm__("sta %v",fire);
 __asm__("nofire: inc %v",songTick);
 __asm__("lda %v",songTick);
 __asm__("and #7");
 __asm__("bne doneirq");
 __asm__("lda %v",songTick);
 __asm__("lsr a");
 __asm__("lsr a");
 __asm__("and #$3e");
 __asm__("tax");
 __asm__("lda #$20");
 __asm__("sta $d404");
 __asm__("lda %v+1,x",tune);
 __asm__("beq bassnote");
 __asm__("sta $d401");
 __asm__("lda %v,x",tune);
 __asm__("sta $d400");
 __asm__("lda #$21");
 __asm__("sta $d404");
 __asm__("bassnote: txa");
 __asm__("and #3");
 __asm__("bne doneirq");
 __asm__("lda #$80");
 __asm__("sta $d412");
 __asm__("lda #$24");
 __asm__("sta $d40f");
 __asm__("lda #$81");
 __asm__("sta $d412");
 __asm__("txa");
 __asm__("and #7");
 __asm__("bne doneirq");
 __asm__("txa");
 __asm__("lsr a");
 __asm__("lsr a");
 __asm__("tax");
 __asm__("lda #$10");
 __asm__("sta $d40b");
 __asm__("lda %v,x",bass);
 __asm__("sta $d407");
 __asm__("lda %v+1,x",bass);
 __asm__("sta $d408");
 __asm__("lda #$11");
 __asm__("sta $d40b");
 __asm__("doneirq: lda $dc0d");
 __asm__("jmp $ea81");
}
static u8 joy(void){
 u8 j=(~REG(0xdc00))&31,p=0;
 if(fire){j|=fire;fire=0;}
 if(j&1)p|=KEY_UP;
 if(j&2)p|=KEY_DOWN;
 if(j&4)p|=KEY_LEFT;
 if(j&8)p|=KEY_RIGHT;
 if(j&16)p|=(mode==LIVE&&!defending&&(j&12))||(mode==READY&&defending&&(j&4))?KEY_B:KEY_A;
 __asm__("sei");REG(0xdc00)=127;
 if(!(REG(0xdc01)&16))p|=KEY_START;
 REG(0xdc00)=255;__asm__("cli");
 return p;
}
static void say(u16 a,const char *s,u8 color){
 while(*s){SCREEN[a]=(*s++)&127;COL[a++]=mode==TITLE?color:8;}
}
static void num(u16 a,u8 n,u8 c){
 SCREEN[a]=48+n/10%10;SCREEN[a+1]=48+n%10;COL[a]=COL[a+1]=8;
}
static void title(void){
 u8 i,j;
 VIC[22]=8;VIC[33]=0;VIC[21]=0;memcpy(FONT,tiles,768);
 memset(SCREEN,32,1000);memset(COL,1,1000);
 memcpy(FONT+768,logo,sizeof(logo));
 for(i=0;i<8;i++){
  for(j=0;j<20;j++){SCREEN[130+i*40+j]=96+i*20+j;COL[130+i*40+j]=i<4?3:7;}
 }
 say(533,"9 ON 9 FOOTBALL",1);say(610,"^_ RIVAL",3);say(690,"<> PACE",3);
 say(853,"FIRE TO START",7);
}
static void setup(void){
 u8 i,j,k;
 u16 a;
 VIC[17]=11;
 memcpy(FONT,tiles,2048);
 memset(SCREEN,32,1000);memset(COL,8,1000);
 for(i=0;i<128;i++){
  k=i<16||i>96?4:i%8==0?3:i%4==0?2:0;
  memset(field[i],k,40);
  field[i][0]=6;field[i][31]=7;
  if(!k)field[i][9]=field[i][22]=5;
  if(i>=17&&i<=97&&(i&7)==1){
   field[i][3]=field[i][27]=96+5-abs1(i-57)/8;
   field[i][4]=field[i][28]=96;
  }
 }
 for(i=0;i<25;i++){
  a=40*i;
  COL[a]=COL[a+31]=7;
  for(j=32;j<40;j++){SCREEN[a+j]=4;COL[a+j]=0;}
 }
 /* Multicolor copies of our letters for the score strip. */
 memcpy(FONT+256,scorefont,512);
 say(73," RUSH ",7);say(153," YOU  ",3);say(273," CPU  ",10);
 say(393," HALF ",13);say(514,"DOWN",3);say(634,"TO GO",3);
 say(753," BALL ",13);say(913,"      ",1);
 /* A small ball and a triangular cursor use separate VIC sprites. */
 memset((u8*)0xf000,0,128);
 for(j=0;j<6;j++){
  REG(0xf000+3*j)=j==0||j==5?48:120;
  REG(0xf040+3*j)=(u8)(255<<(j>>1))>>(j>>1);
 }
 SCREEN[1016]=192;SCREEN[1017]=193;
 VIC[39]=2;VIC[40]=7;VIC[16]=0;VIC[21]=3;
 VIC[22]=24;VIC[34]=1;VIC[35]=6;VIC[33]=5;VIC[17]=27;

}
static void actor(u8 n){
 int x=122+man[n].x/12;
 int y=world(man[n].z)-(view&~7)-10;
 u16 a;u8 f;
 if(y<0||y>183||x<0||x>239)return;
 a=(y>>3)*40+(x>>3);
 f=128+((x&4)>>1)+(y&4)+((mode==LIVE?(tick+n)&3:0)<<3);
 f=128+((f-128)&14)+((f&16)<<1)+(offense(n)==defending?64:0);
 BACK[a]=f;BACK[a+1]=f+1;BACK[a+40]=f+16;BACK[a+41]=f+17;
}
static void flip(void){
 __asm__("ldx #31");
 __asm__("Lflip: lda $c400,x");
 __asm__("sta $c000,x");
 __asm__("lda $c428,x");__asm__("sta $c028,x");
 __asm__("lda $c450,x");__asm__("sta $c050,x");
 __asm__("lda $c478,x");__asm__("sta $c078,x");
 __asm__("lda $c4a0,x");__asm__("sta $c0a0,x");
 __asm__("lda $c4c8,x");__asm__("sta $c0c8,x");
 __asm__("lda $c4f0,x");__asm__("sta $c0f0,x");
 __asm__("lda $c518,x");__asm__("sta $c118,x");
 __asm__("lda $c540,x");__asm__("sta $c140,x");
 __asm__("lda $c568,x");__asm__("sta $c168,x");
 __asm__("lda $c590,x");__asm__("sta $c190,x");
 __asm__("lda $c5b8,x");__asm__("sta $c1b8,x");
 __asm__("lda $c5e0,x");__asm__("sta $c1e0,x");
 __asm__("lda $c608,x");__asm__("sta $c208,x");
 __asm__("lda $c630,x");__asm__("sta $c230,x");
 __asm__("lda $c658,x");__asm__("sta $c258,x");
 __asm__("lda $c680,x");__asm__("sta $c280,x");
 __asm__("lda $c6a8,x");__asm__("sta $c2a8,x");
 __asm__("lda $c6d0,x");__asm__("sta $c2d0,x");
 __asm__("lda $c6f8,x");__asm__("sta $c2f8,x");
 __asm__("lda $c720,x");__asm__("sta $c320,x");
 __asm__("lda $c748,x");__asm__("sta $c348,x");
 __asm__("lda $c770,x");__asm__("sta $c370,x");
 __asm__("lda $c798,x");__asm__("sta $c398,x");
 __asm__("lda $c7c0,x");__asm__("sta $c3c0,x");
 __asm__("dex");
 __asm__("bmi Lready");
 __asm__("jmp Lflip");
 __asm__("Lready: nop");
}
static void pin(u8 id,int x,int z,int h){
 int xx=148+(x>>4)*11/8,y=world(z)-(view&~7)+50-h;
 if(y<50||y>=244)y=0;
 VIC[id*2]=xx;VIC[id*2+1]=y;
 if(xx>255)VIC[16]|=1<<id;
}
static void display(void){
 u8 i,r;
 u16 a;
 if(mode==TITLE){
  if(prevMode!=TITLE)title();
  if(prevMode!=TITLE||lastHit){
   say(620,"                ",1);say(620,levels[level],1);
   say(700,"        ",1);say(700,speeds[tempo],1);
  }return;
 }
 if(prevMode==TITLE)setup();
 if(prevMode==mode&&(mode==DEAD||mode==OVER||mode==READY&&kicking))return;

 r=view>>3;
 {
  memcpy(BACK,field[r],1000);

 }
 if(!kicking){
  i=(world(line)>>3)-r;
  if(i<25){a=40*i;BACK[a+1]=BACK[a+30]=8;}
 }
 for(i=18;i>0;i--)actor(i-1);
 VIC[16]=0;
 if(air)pin(0,ballx,ballz,high/18);
 else pin(0,man[carrier].x+70,man[carrier].z,9);
 i=defending?choice:carrier;
 pin(1,man[i].x,man[i].z,18);
 if(mode!=prevMode||tick%2==0){
  num(195,points,1);num(315,cpuScore,1);num(435,half,1);
  num(473,clockLeft/60,7);say(475,":",7);num(476,clockLeft%60,7);
  num(555,down,1);num(675,(line-spot+99)/100,7);num(795,rung[(u16)limit(focusZ,0,10000)>>4],1);
  say(833,defending?" DEF  ":" OFF  ",3);
 }
 if(prevMode!=mode||paused||lastHit||mode==AIM){
  for(i=0;i<3;i++)say(873+i*40,"      ",1);
  if(paused)say(913,"PAUSED",7);
  else if(mode==OVER)say(913,points==cpuScore?"DRAW":points>cpuScore?"WIN":"LOSS",7);
  else if(mode==DEAD){
   say(873,notice==TD?"TD!":notice==LOST?"LOST":notice==FIRST?"FIRST":notice==PICK?"PICK":notice==PUNT?"PUNT":notice==MISS?"MISS":notice==XP||notice==FG?"GOOD":"STOP",7);
  }else if(mode==AIM){
   say(873," KICK ",1);say(913,"  ==  ",7);say(953+limit(3+(aim+wave(wait*5,tryPoint?345:420))/140,0,5),"^",1);
  }else say(913,mode==READY?" FIRE ":" LIVE ",7);
 }

 flip();
}
void main(void){
 u8 j;
 __asm__("sei");
 REG(0xdd00)&=252;VIC[24]=2;VIC[32]=0;VIC[17]=27;VIC[22]=8;
 REG(0xdc02)=255;REG(0xdc03)=0;REG(0xdc00)=255;
 memcpy(FONT,tiles,2048);
 for(j=0;j<25;j++)SID[j]=0;
 SID[24]=13;SID[5]=9;SID[6]=0x46;SID[12]=10;SID[13]=0x68;SID[19]=6;SID[20]=2;
 begin();
 *(void (**)(void))0x0314=musicIRQ;
 REG(0xdc0d)=129;
 __asm__("cli");
 while(1){
  j=songTick;run(joy());display();prevMode=mode;
  while((u8)(songTick-j)<(mode==LIVE||mode==FLY||mode==AIM||(!kicking&&mode==READY)?10:3)){}

 }
}
