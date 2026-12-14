int main(){
 n64_init();textures();half=1;newHalf();int ok=0,mask=0;
 update(PAD_A,PAD_A);
 for(int j=0;j<26;j++)update(0,0);
 if(!air&&kicking&&mode==LIVE){ok+=1;mask|=1<<0;}
 finish(STOP);wait=40;update(0,0);
 if(!kicking&&mode==READY&&down==1){ok+=1;mask|=1<<1;}
 update(PAD_A,PAD_A);update(PAD_LEFT|PAD_B,PAD_B);
 for(int j=0;j<6;j++)update(0,0);
 if(carrier==1&&!air&&used){ok+=1;mask|=1<<2;}
 update(PAD_A,PAD_A);
 if(passed&&air&&target==10){ok+=1;mask|=1<<3;}
 for(int j=0;j<13;j++)update(0,0);
 if(carrier==10&&!air){ok+=1;mask|=1<<4;}
 possession(6000,0,0);
 for(int i=0;i<4;i++){
 update(PAD_A,PAD_A);man[0].x=1370;update(PAD_RIGHT,0);
 if(i==3&&mode==DEAD&&notice==LOST){ok+=1;mask|=1<<5;}
 wait=31;update(0,0);}
 if(defending&&mode==READY){ok+=1;mask|=1<<6;}
 update(PAD_A,PAD_A);update(PAD_A,PAD_A);
 if(choice==8&&dash==12){ok+=1;mask|=1<<7;}
 update(PAD_START,PAD_START);if(paused){ok+=1;mask|=1<<8;}update(PAD_START,PAD_START);
 man[0].z=line;finish(STOP);if(notice==FIRST&&down==1){ok+=1;mask|=1<<9;}
 wait=32;update(0,0);
 update(PAD_A,PAD_A);man[0].z=9995;update(PAD_UP,0);
 wait=32;update(0,0);
 if(mode==AIM&&tryPoint&&cpuScore==6){ok+=1;mask|=1<<10;}
 for(int j=0;j<44;j++)update(0,0);
 if(notice==XP&&cpuScore==7){ok+=1;mask|=1<<11;}
 wait=32;update(0,0);
 if(!defending&&kicking){ok+=1;mask|=1<<12;}
 clockLeft=0;mode=LIVE;finish(STOP);wait=31;update(0,0);
 if(half==2&&defending){ok+=1;mask|=1<<13;}
 clockLeft=0;mode=LIVE;finish(STOP);wait=31;update(0,0);
 if(mode==OVER){ok+=1;mask|=1<<14;}
 update(PAD_START,PAD_START);if(half==1&&points==0&&cpuScore==0){ok+=1;mask|=1<<15;}
 possession(7300,0,0);
 update(PAD_DOWN|PAD_A,PAD_A);if(mode==AIM&&!tryPoint){ok+=1;mask|=1<<16;}
 update(PAD_A,PAD_A);for(int j=0;j<28;j++)update(0,0);
 if(notice==FG&&points==3){ok+=1;mask|=1<<17;}
 possession(3450,0,0);
 update(PAD_DOWN|PAD_A,PAD_A);update(PAD_A,PAD_A);
 for(int j=0;j<28;j++)update(0,0);
 if(notice==PUNT&&points==3){ok+=1;mask|=1<<18;}
 possession(7500,0,0);
 update(PAD_DOWN|PAD_A,PAD_A);wait=11;update(PAD_A,PAD_A);
 for(int j=0;j<28;j++)update(0,0);
 if(notice==MISS&&points==3){ok+=1;mask|=1<<19;}
 two=1;possession(4300,1,0);
 hit2=pad2=PAD_A;update(PAD_B,PAD_B);if(choice==7&&mode==LIVE){ok+=1;mask|=1<<20;}
 pad2=hit2=PAD_RIGHT|PAD_B;update(0,0);if(target==2&&air){ok+=1;mask|=1<<21;}
 two=pad2=hit2=0;
 for(int i=0;i<5;i++){
  mode=TITLE;level=0;update(PAD_START,PAD_START);
  for(int n=0;n<i;n++)update(PAD_DOWN,PAD_DOWN);
  if(level!=i||mode!=SELECT)continue;
  update(PAD_A,PAD_A);
  if(!kicking||mode!=READY)continue;
  possession(4500,1,0);update(PAD_B,PAD_B);
  int start=man[0].z;update(0,0);
  int dx=man[0].x,dz=man[0].z-start,v=strideStep(30+2*i);
  if(abs1(dx*dx+dz*dz-v*v)<=v){ok++;mask|=1<<(22+i);}
 }
 possession(4300,0,0);mode=LIVE;
 int z0=man[0].z;
 simulate(PAD_UP,0);
 if(man[0].z-z0==15){ok++;mask|=1<<27;}
 int h0=gait[0];simulate(0,0);
 if(!speed[0]&&h0==gait[0]){ok++;mask|=1<<28;}
 int x0=man[0].x;z0=man[0].z;
 simulate(PAD_UP|PAD_RIGHT,0);
 int a=man[0].x-x0,b=man[0].z-z0;
 if(a*a+b*b==225){ok++;mask|=1<<29;}
 int more=0;
 possession(4300,0,0);mode=LIVE;z0=man[0].z;
 for(int i=0;i<67;i++){
  for(int j=5;j<18;j++)if(!offense(j))man[j].z=9200;
  simulate(PAD_UP,0);
 }
 if(mode==LIVE&&man[0].z-z0==1005&&clockLeft>0){ok++;more|=1;}
 for(int j=0;j<3;j++){
  two=j!=0;possession(4300,j!=2,0);
  int select=j==1?PAD_B:PAD_A;
  pad2=hit2=j==2?select:PAD_A;
  update(j==2?PAD_A:select,j==2?PAD_A:select);
  pad2=hit2=0;
  Player *u=&man[choice];int x=u->x,z=u->z;
  for(int i=0;i<20;i++)simulate(0,0);
  if(mode!=LIVE||x!=u->x||z!=u->z)continue;
  if(j==2)pad2=PAD_LEFT;
  simulate(j==2?0:PAD_LEFT,0);pad2=0;
  if(u->x>=x)continue;
  x=u->x;simulate(0,0);
  if(u->x==x&&u->z==z&&!speed[choice]){ok++;more|=2<<j;}
 }
 two=pad2=hit2=0;mode=TITLE;update(PAD_LEFT,PAD_LEFT);
 int total=0;for(play=1;play<=20;play++)total+=strideStep(35);
 if(tempo==0&&total==190){ok++;more|=16;}
 possession(4300,0,0);mode=LIVE;
 update(PAD_START,PAD_START);update(PAD_RIGHT,PAD_RIGHT);update(PAD_RIGHT,PAD_RIGHT);
 total=0;for(play=1;play<=20;play++)total+=strideStep(35);
 if(tempo==2&&paused&&total==400){ok++;more|=32;}
 for(;;){n64_clear(D);for(int k=0;k<36;k++)n64_rect(16+k*8,90,6,10,(k<30?mask&(1<<k):more&(1<<(k-30)))?B:O);n64_number(120,120,ok,W);n64_text(144,120,"/36",W);n64_flip();}
}
