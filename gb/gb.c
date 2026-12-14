#define LY REG(0xff44)
#define LCD REG(0xff40)
#define JOY REG(0xff00)
#define PUT(a,b) do{while(REG(0xff41)&2){} *(volatile u8*)(a)=(b);}while(0)
__at(0xcf00) static u8 obj[160];
static const u8 transfer[]={0x3e,0xcf,0xe0,0x46,0x3e,40,0x3d,0x20,0xfd,0xc9};
static int prior;
static u8 slot;
static void sync(void){
 while(LY>=144){}while(LY<144){}
}
static u8 pad(void){
 u8 a,b;JOY=32;a=JOY;a=JOY;a=JOY;JOY=16;b=JOY;b=JOY;b=JOY;JOY=48;
 return ~((a<<4)|(b&15));
}
static void snd(void){
 u16 v;
 if(phase%3<(mode==TITLE?1:2)){
  v=tune[phase/3];
  if(v){REG(0xff11)=128;REG(0xff12)=0x82;REG(0xff13)=v;REG(0xff14)=128|(v>>8);}
  if(phase%12<(mode==TITLE?1:2)){
   v=bass[phase/12];REG(0xff16)=64;REG(0xff17)=0x74;REG(0xff18)=v;REG(0xff19)=128|(v>>8);
  }
  if(phase%6<(mode==TITLE?1:2)){REG(0xff21)=0x71;REG(0xff22)=phase%12?0x32:0x62;REG(0xff23)=128;}
 }
 if(mode==DEAD&&prevMode!=DEAD){REG(0xff12)=0x93;REG(0xff13)=192;REG(0xff14)=135;}
 phase+=mode==TITLE?1:2;if(phase>=192)phase-=192;
}
static void txt(u16 a,const char *s){
 u8 v;
 while(*s){v=*s++;PUT(a,v);a++;}
}
static void number(u16 addr,u8 n){
 u8 v=48+n/10%10;PUT(addr,v);v=48+n%10;PUT(addr+1,v);
}
static void row(int r){
 u8 i,v;u16 a=0x9800+((r&31)<<5);
 const u8 *src=turf+(r<<4);
 for(i=0;i<16;i++){v=*src++;PUT(a,v);a++;}
}
static void page(u8 title){
 u16 i;u8 y,x;
 if(LCD&128)sync();
 LCD=0;
 for(i=0;i<2048;i++)REG(0x9800+i)=32;
 if(title)for(i=0;i<1536;i++)REG(0x8000+i)=tiles[i];
  else for(i=1536;i<sizeof(tiles);i++)REG(0x8000+i)=tiles[i];
 REG(0xff42)=0;REG(0xff43)=0;
 if(title){
  for(i=0;i<sizeof(logo);i++)REG(0x8600+i)=logo[i];
  for(y=0;y<8;y++)for(x=0;x<20;x++)REG(0x9820+32*y+x)=96+y*20+x;
  txt(0x9943,"9 ON 9 FOOTBALL");txt(0x9a04,"PRESS START");LCD=0x91;
 }else{
  prior=-200;
  for(i=0;i<160;i++)obj[i]=0;
  ((void(*)(void))0xff80)();
  txt(0x9c00,"YOU");txt(0x9c60,"CPU");txt(0x9cc0,"HALF");
  txt(0x9d40,"DOWN");txt(0x9da0,"TOGO");txt(0x9e00,"BALL");
  REG(0xff4a)=0;REG(0xff4b)=135;LCD=0xf7;
 }
}
static void add(int x,int y,u8 k){
 if(y< -15||y>143)return;
 obj[slot++]=y+16;obj[slot++]=x+8;obj[slot++]=128+k*2;obj[slot++]=(k>=4&&k<=7)?16:0;
}
static void draw(void){
 int r=view>>3,i,y,x;u8 f;
 if(mode==TITLE){
  if(prevMode!=TITLE)page(1);
  if(lastHit||prevMode!=TITLE){
   txt(0x9981,"^_              ");txt(0x9985,levels[level]);
   txt(0x99c1,"<>  PACE        ");txt(0x99ca,speeds[tempo]);}
  return;
 }
 if(prevMode==TITLE)page(0);
 if(r!=prior){
  if(abs1(r-prior)>3){for(i=r;i<=r+18;i++)row(i);}
  else if(r>prior){for(i=prior+19;i<=r+18;i++)row(i);}
  else for(i=r;i<prior;i++)row(i);
  prior=r;
 }
 if(mode!=prevMode||tick%2==0){
  number(0x9c21,points);number(0x9c81,cpuScore);number(0x9ce1,half);
  number(0x9d00,clockLeft/60);f=108+(clockLeft/60)%10;PUT(0x9d01,f);number(0x9d02,clockLeft%60);
  number(0x9d61,down);number(0x9dc1,(line-spot+99)/100);
  txt(0x9e20,"    ");number(0x9e21,rung[(u16)limit(focusZ,0,10000)>>4]);
 }
 txt(0x9d20,defending?"DEF ":"OFF ");
 txt(0x9de0,paused?"HOLD":mode==READY?"SNAP":mode==DEAD?"STOP":mode==FLY?"KICK":air?(kicking?"KICK":"PASS"):"LIVE");
 if(mode==AIM||paused||mode==DEAD||mode==OVER||mode==READY){
   txt(0x9de0,"    ");
   if(mode==DEAD)txt(0x9de0,notice==TD?"TD!":notice==FIRST?"1ST":notice==PICK?"PICK":notice==LOST?"TURN":notice==PUNT?"PUNT":notice==MISS?"MISS":notice==XP||notice==FG?"GOOD":"STOP");
   if(mode==READY)txt(0x9de0,defending?"A/B ":kicking?"KICK":"SNAP");
   if(mode==OVER)txt(0x9de0,points>cpuScore?"WIN":points==cpuScore?"TIE":"LOSS");
   if(paused)txt(0x9de0,"HOLD");
   if(mode==AIM){txt(0x9e20,"    ");txt(0x9de0,"KICK");txt(0x9e00," <> ");txt(0x9e20+limit(2+(aim+wave(wait*5,tryPoint?345:420))/180,0,3),"^");}
 }else txt(0x9e00,"BALL");
 slot=0;
 i=defending?choice:carrier;
 add(60+man[i].x/25,world(man[i].z)-view-25,8);
 if(air)add(60+ballx/25,world(ballz)-view-(high>>4)-8,9);
 else add(64+man[carrier].x/25,world(man[carrier].z)-view-13,9);
 for(i=0;i<18;i++){
  y=world(man[i].z)-view;x=60+man[i].x/25;
  f=mode==LIVE?((tick>>1)+i)&3:0;
  if(offense(i)==defending)f+=4;
  if(man[i].stun||(defending&&choice==i&&dash>7))f=11;
  add(x,y-12,f);
 }
 if(!kicking){y=world(line)-view-7;add(7,y,10);add(113,y,10);}
 while(slot<96){obj[slot]=0;slot+=4;}
}
void main(void){
 u8 i,held=0;
 for(i=0;i<sizeof(transfer);i++)REG(0xff80+i)=transfer[i];
 REG(0xff47)=0xe4;REG(0xff48)=0xe0;REG(0xff49)=0xc0;REG(0xff26)=128;REG(0xff24)=119;REG(0xff25)=255;
 begin();
 while(1){
  run(held|pad());draw();snd();prevMode=mode;
  sync();
  if(mode!=TITLE){REG(0xff42)=view;((void(*)(void))0xff80)();}
  held=pad();sync();held|=pad();
 }
}
