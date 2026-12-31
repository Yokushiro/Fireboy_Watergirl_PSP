#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <pspaudio.h>
#include <pspge.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "game.h"
#include "audio.h"
PSP_MODULE_INFO("Twin Relay",0,0,2);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER|PSP_THREAD_ATTR_VFPU);
#define SW 480
#define SH 272
#define RGB(r,g,b) (0xff000000u|((unsigned)(b)<<16)|((unsigned)(g)<<8)|(unsigned)(r))
static unsigned int __attribute__((aligned(16))) list[262144];
typedef struct { unsigned color; short x,y,z; } Vertex;
static void rect(int x,int y,int w,int h,unsigned col){
 if(w<=0||h<=0)return;
 Vertex*v=sceGuGetMemory(2*sizeof *v);v[0]=(Vertex){col,x,y,0};v[1]=(Vertex){col,x+w,y+h,0};
 sceGuDrawArray(GU_SPRITES,GU_COLOR_8888|GU_VERTEX_16BIT|GU_TRANSFORM_2D,2,0,v);
}
static const unsigned char font[36][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};
static void label(int x,int y,const char*s,int scale,unsigned c){
 for(;*s;s++,x+=6*scale){
  int ch=*s;if(ch>='a'&&ch<='z')ch-=32;
  if(ch=='-'){rect(x,y+3*scale,4*scale,scale,c);continue;}
  if(ch=='.'){rect(x+2*scale,y+6*scale,scale,scale,c);continue;}
  if(ch=='/'){for(int z=0;z<5;z++)rect(x+(4-z)*scale,y+z*scale,scale,scale,c);continue;}
  if(ch==':'){rect(x+2*scale,y+2*scale,scale,scale,c);rect(x+2*scale,y+5*scale,scale,scale,c);continue;}
  int k=ch>='A'&&ch<='Z'?ch-'A':ch>='0'&&ch<='9'?26+ch-'0':-1;if(k<0)continue;
  for(int j=0;j<7;j++)for(int i=0;i<5;i++)if(font[k][j]&(16>>i))rect(x+i*scale,y+j*scale,scale,scale,c);
 }
}
static const unsigned pale=0xffe6f4f1, dim=0xff8a9ca3, amber=0xff48a3ef, teal=0xffb7e43b;
static void center(int y,const char*s,int sz,unsigned c){label((SW-(int)strlen(s)*6*sz)/2,y,s,sz,c);}
static void start_gu(void){
 sceGuInit();sceGuStart(GU_DIRECT,list);
 sceGuDrawBuffer(GU_PSM_8888,(void*)0,512);sceGuDispBuffer(SW,SH,(void*)0x88000,512);
 sceGuOffset(2048-SW/2,2048-SH/2);sceGuViewport(2048,2048,SW,SH);sceGuScissor(0,0,SW,SH);
 sceGuEnable(GU_SCISSOR_TEST);sceGuDisable(GU_DEPTH_TEST);sceGuDisable(GU_TEXTURE_2D);sceGuDisable(GU_CULL_FACE);
 sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuDisplay(GU_TRUE);
}
static const char*zone_names[]={"01  SERVICE DECK","02  TRANSIT FOUNDRY","03  SIGNAL CORE"};
typedef struct {unsigned bg,mid,far,tile,face,edge,light,trim;} Palette;
static Palette palette(int z){
 if(z==1)return (Palette){RGB(23,20,30),RGB(44,31,37),RGB(35,25,32),RGB(62,46,53),RGB(91,63,54),RGB(151,93,61),RGB(251,159,78),RGB(95,49,46)};
 if(z==2)return (Palette){RGB(13,20,37),RGB(29,40,67),RGB(22,29,53),RGB(39,53,78),RGB(59,76,108),RGB(97,133,173),RGB(122,190,255),RGB(70,49,106)};
 return (Palette){RGB(12,26,34),RGB(28,48,57),RGB(18,36,45),RGB(36,58,65),RGB(54,80,87),RGB(92,131,129),RGB(89,209,187),RGB(36,88,89)};
}
static void backdrop(int zone,int frame){
 Palette p=palette(zone);rect(0,0,480,272,p.bg);
 for(int x=0;x<480;x+=80){
  rect(x+2,29,76,232,p.far);rect(x+6,32,68,226,p.bg);rect(x+8,35,64,3,p.mid);
  if(zone==0){rect(x+11,47,45,158,p.far);rect(x+14,51,39,148,p.bg);for(int y=59;y<192;y+=17)rect(x+15,y,37,2,p.mid);}
  if(zone==1){rect(x+20,50,24,150,p.mid);rect(x+24,54,16,142,p.far);for(int y=58;y<197;y+=30){rect(x+18,y,28,5,p.trim);rect(x+26,y+8,12,2,p.trim);}}
  if(zone==2){rect(x+20,39,40,181,p.mid);rect(x+24,43,32,173,p.far);for(int y=50;y<205;y+=28){rect(x+28,y,24,17,p.bg);rect(x+33,y+4,14,2,p.trim);if((frame/50+x/80+y/28)%3==0)rect(x+35,y+9,10,2,p.edge);}}
  rect(x+76,28,4,236,p.mid);rect(x+77,28,1,236,p.edge);
 }
 for(int y=48;y<256;y+=90){rect(0,y,480,5,p.mid);rect(0,y+1,480,1,p.trim);for(int x=13;x<480;x+=42)rect(x,y+5,3,7,p.mid);}
 for(int i=0;i<18;i++){unsigned k=(unsigned)(i*127+zone*93);int x=(k*71+frame/3)%480,y=30+(k*43+frame/5)%210;rect(x,y,1+(i%3==0),1,p.trim);}
}
static const char *atlas[18]={
 ".....HHHHHH.....", "....HHHHHHHH....", "...HHHHHHHHHH...", "...HSSSSSSSSH...",
 "...HSEESSEESH...", "...HSSSSSSSSH...", "..AHHHHHHHHHHA..", ".AAABBBBBBBBAAA.",
 ".AASBBBBBBBBSAA.", ".AASBBHHHBBBSAA.", ".AASBBHHHBBBSAA.", ".AASBBBBBBBBSAA.",
 "..AHHHHHHHHHHA..", "....SSS..SSS....", "...SSSS..SSSS...", "...BBBB..BBBB...",
 "..BBBBB..BBBBB..", "..HHHHH..HHHHH.."
};
static const char *volt[18]={
 ".......L........", "......LLL.......", ".......H........", "....HHHHHHHH....",
 "...HCCCCCCCCH...", "..HCSSEEESSCCH..", "..HCSSEEEESCCH..", "...HCCCCCCCCH...",
 "....HCCCC C H...", "....BBBLLBBB....", "...BBCCLLCCBB...", "..BB.CCLLCC.BB..",
 "..B..CCCCCC..B..", ".....HCCCC H....", ".....SS.SSS.....", "....SS...SS.....",
 "...CCC...CCC....", "...HHH...HHH...."
};
static void robot(int i,int x,int y,int scale,int frame,int moving,int face){
 const char**art=i?volt:atlas;unsigned pal[128]={0};
 pal['H']=i?RGB(135,226,217):RGB(255,215,141);pal['A']=RGB(196,103,54);pal['B']=i?RGB(34,74,93):RGB(174,100,61);
 pal['C']=RGB(48,154,166);pal['S']=RGB(13,32,44);pal['E']=RGB(233,255,248);pal['L']=RGB(176,255,204);
 int bob=moving?((frame/3)&1):((frame/35)&1);int flip=face<0;
 for(int row=0;row<18;row++)for(int col=0;col<16;col++){
  char ch=art[row][flip?15-col:col];if(!ch||ch=='.'||ch==' ')continue;
  unsigned c=pal[(unsigned char)ch];if(!c)continue;
  if(ch=='E'&&(frame%151<5))c=pal['S'];
  int dy=(row<13?bob:0);if(moving&&row>=13)dy=((col<8)==((frame/3)&1))?0:-1;
  rect(x+col*scale,y+(row+dy)*scale,scale,scale,c);
 }
}
static void tile(int x,int y,int type,Palette p,int zone,int frame){
 int a=x*20,b=26+y*20;
 if(type=='#'){
  rect(a,b,20,20,p.tile);rect(a,b,20,3,p.edge);rect(a+2,b+4,16,13,p.face);rect(a+3,b+5,14,1,p.edge);
  rect(a+2,b+18,16,2,p.far);rect(a+3,b+7,2,2,p.far);rect(a+15,b+14,2,2,p.far);
  if(zone==1){for(int k=0;k<4;k++)rect(a+6+k*2,b+9+k,2,2,p.trim);}
  else if(zone==2){rect(a+8,b+7,4,7,p.trim);rect(a+9,b+8,2,5,p.light);}
  else {rect(a+6,b+8,8,2,p.trim);rect(a+6,b+11,8,2,p.trim);}
 }else if(type=='^'){
  rect(a+1,b+15,18,5,p.trim);
  for(int i=0;i<4;i++){rect(a+2+i*4,b+5+(frame/5+i)%3,2,10,RGB(242,101,83));rect(a+1+i*4,b+10,4,5,p.light);}
 }
}
static void star(int x,int y,int on,unsigned color){
 unsigned c=on?color:RGB(57,69,82);
 rect(x+3,y,2,8,c);rect(x,y+3,8,2,c);rect(x+1,y+1,6,6,c);rect(x+3,y+3,2,2,on?pale:c);
}
static int cores(unsigned n){return !!(n&1)+!!(n&2)+!!(n&4);}
static void panel(int x,int y,int w,int h,unsigned accent){
 rect(x+4,y+4,w,h,RGB(2,7,13));rect(x,y,w,h,RGB(10,21,32));rect(x,y,w,2,accent);rect(x,y+h-2,w,2,RGB(43,62,77));
 rect(x,y,2,h,RGB(40,56,70));rect(x+w-2,y,2,h,RGB(40,56,70));
}
static void draw_game(Game*g,Level*l,int level,int frame,Bot prev[2],int sub,int selected,int solo){
 Palette p=palette(l->zone);backdrop(l->zone,frame);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)if(l->tiles[y][x]!=' ')tile(x,y,l->tiles[y][x],p,l->zone,frame);
 for(int j=0;j<l->gate_count;j++){
  Gate gate=l->gates[j];int px=gate.plate.x*20,py=26+gate.plate.y*20+17;unsigned owner=gate.owner?teal:amber;
  rect(px+1,py,18,3,gate_open(g,l,j)?pale:owner);rect(px+4,py-2,12,2,owner);
  int gx=gate.x*20;
  if(!gate_open(g,l,j)){rect(gx+3,26,14,220,p.trim);rect(gx+6,26,8,220,p.face);for(int y=26;y<246;y+=20){rect(gx+3,y,14,3,p.edge);rect(gx+8,y+5,4,7,owner);}}
  else {rect(gx+3,26,14,5,p.edge);rect(gx+8,31,4,4,teal);}
  int rx=gate.relay.x*20,ry=26+gate.relay.y*20;
  rect(rx+3,ry+5,14,15,p.mid);rect(rx+5,ry+7,10,10,p.face);rect(rx+7,ry+9,6,6,(g->latched&(1u<<j))?pale:(gate.owner?amber:teal));
  rect(rx+8,ry+10,4,4,(g->latched&(1u<<j))?teal:p.bg);
 }
 for(int j=0;j<CORE_MAX;j++)if(!(g->cores&(1u<<j))){
  int x=l->core[j].x*20+10,y=26+l->core[j].y*20+9+((frame/12+j)%3)-1;
  rect(x-2,y-6,4,12,p.light);rect(x-5,y-3,10,6,p.light);rect(x-3,y-3,6,6,pale);rect(x-1,y-2,2,4,RGB(255,255,255));
 }
 for(int i=0;i<2;i++){
  int x=l->exit[i].x*20,y=26+l->exit[i].y*20;unsigned c=i?teal:amber;
  rect(x+1,y,18,20,p.mid);rect(x+3,y+2,14,18,p.bg);rect(x+1,y,18,3,c);rect(x+1,y,2,20,c);rect(x+17,y,2,20,c);rect(x+7,y+6,6,2,p.edge);
 }
 if(!g->dead)for(int i=0;i<2;i++){
  Bot b=g->b[i];int x=prev[i].x*20+(b.x-prev[i].x)*20*sub/STEP_FRAMES,y=26+prev[i].y*20+(b.y-prev[i].y)*20*sub/STEP_FRAMES;
  if(g->won){x=b.x*20;y=26+b.y*20;}
  robot(i,x+2,y,1,frame,b.x!=prev[i].x,b.x<prev[i].x?-1:1);
  if(solo&&selected==i)rect(x+7,y-3,6,2,pale);
 }
 rect(0,0,480,26,RGB(8,18,28));rect(0,24,480,2,p.trim);
 char s[60];snprintf(s,sizeof s,"%02d  %s",level+1,l->name);label(8,4,s,1,pale);
 const char*hint=level==0?"ATLAS HOLDS AMBER PLATE - VOLT ACTIVATES RELAY":level==2?"VOLT HOLDS TEAL PLATE - ATLAS ACTIVATES RELAY":l->gate_count==2?"TWO RELAYS - MATCH ROBOT TO PLATE COLOR":"BOTH ROBOTS TO THEIR COLORED EXITS";
 label(8,15,hint,1,dim);
 snprintf(s,sizeof s,"%02d.%01d SEC",g->ticks/10,g->ticks%10);label(320,4,s,1,pale);
 snprintf(s,sizeof s,"DATA %d/3",cores(g->cores));label(418,4,s,1,p.light);
 for(int j=0;j<l->gate_count;j++)rect(320+j*17,15,12,5,g->latched&(1u<<j)?teal:p.trim);
}
static void draw_menu(const Progress*p,int level,int frame,int err){
 Palette q=palette(level/6);backdrop(level/6,frame);panel(11,10,458,252,q.light);
 label(24,22,"TWIN RELAY",3,pale);label(25,49,"RESTORE THE STATION. RETURN TO EARTH.",1,dim);
 robot(0,366,17,2,frame,0,1);robot(1,418,17,2,frame,0,-1);
 int total=0;for(int i=0;i<LEVEL_COUNT;i++)total+=p->stars[i];
 char text[64];snprintf(text,sizeof text,"DATA MEDALS %02d/54",total);label(25,67,text,1,amber);
 for(int z=0;z<3;z++){
  int y=88+40*z;Palette a=palette(z);label(25,y+8,zone_names[z],1,a.light);
  for(int j=0;j<6;j++){
   int i=z*6+j,x=169+j*46;int available=i<=p->unlocked;
   rect(x,y,42,30,i==level?a.light:RGB(46,61,73));rect(x+2,y+2,38,26,available?a.bg:RGB(21,27,34));
   snprintf(text,sizeof text,"%02d",i+1);label(x+13,y+4,text,1,available?pale:dim);
   for(int k=0;k<3;k++)star(x+6+k*10,y+17,k<p->stars[i],a.light);
  }
 }
 Level l;level_load(level,&l);snprintf(text,sizeof text,"%02d  %s",level+1,l.name);label(25,214,text,1,pale);
 if(p->best[level]){snprintf(text,sizeof text,"BEST %02d.%01d SEC",p->best[level]/10,p->best[level]%10);label(310,214,text,1,amber);}
 label(25,229,"DPAD CHOOSE   X PLAY   TRI TUTORIAL",1,dim);
 snprintf(text,sizeof text,"L MODE: %s   R AUDIO: %s",p->solo?"SOLO":"DUAL",p->mute?"OFF":"ON");label(25,245,text,1,err?RGB(255,120,110):q.light);
}
static void splash(int frame,int ending,const Progress*progress){
 backdrop(ending?2:0,frame);panel(22,16,436,240,ending?amber:teal);
 center(30,ending?"STATION ONLINE":"TWIN RELAY",5,pale);
 center(72,ending?"SIGNAL RESTORED":"DISTRESS SIGNAL  07:31",1,teal);
 rect(95,93,290,74,RGB(14,32,41));rect(95,93,290,2,RGB(55,93,103));
 for(int i=0;i<6;i++)rect(113+i*46,100,2,58,RGB(26,52,61));
 robot(0,164,103,3,frame,0,1);robot(1,269,103,3,frame,0,-1);
 if(ending){
  center(180,"ATLAS AND VOLT BROUGHT THE ARRAY BACK ONLINE.",1,pale);
  center(195,"RESCUE BEACON RECEIVED. THE WAY HOME IS OPEN.",1,pale);
  int total=0;for(int i=0;i<LEVEL_COUNT;i++)total+=progress->stars[i];
  char t[48];snprintf(t,sizeof t,"MEDALS EARNED: %02d / 54",total);center(211,t,1,amber);
  center(237,"X RETURN TO LEVEL MAP",1,teal);
 }else{
  center(180,"THE ORBITAL STATION HAS LOST ITS POWER RELAYS.",1,pale);
  center(195,"TWO SERVICE ROBOTS REMAIN. RECONNECT THE ARRAY.",1,pale);
  center(210,"THEN SEND A SIGNAL AND FIND THE WAY HOME.",1,pale);
  center(237,"X BEGIN MISSION",1,teal);
 }
}
static void overlay(const char*title,const char*detail,unsigned accent){
 panel(36,74,408,124,accent);center(88,title,3,pale);center(143,detail,1,dim);
}
static void tutorial(int solo,int frame){
 panel(16,16,448,240,teal);center(30,"FIELD MANUAL",3,pale);
 robot(0,42,63,3,frame,0,1);robot(1,235,63,3,frame,0,1);
 label(102,68,"ATLAS",2,amber);label(102,89,"HEAVY ENGINEER",1,pale);label(102,103,"JUMP 2 CELLS",1,dim);
 label(295,68,"VOLT",2,teal);label(295,89,"LIGHT SCOUT",1,pale);label(295,103,"JUMP 3 CELLS",1,dim);
 center(133,solo?"SOLO: DPAD X - L OR R SWITCH ROBOT":"DUAL: DPAD X - ATLAS   ANALOG O - VOLT",1,pale);
 center(148,"SQUARE TRIANGLE ALSO MOVE VOLT",1,dim);
 center(164,"MATCH PLATE COLOR. OTHER ROBOT LOCKS RELAY.",1,pale);
 center(179,"JUMP OVER GAPS AND LIVE CABLES. COLLECT DATA.",1,pale);
 center(194,"BOTH ROBOTS MUST REACH THEIR EXIT.",1,pale);
 center(210,"3 MEDALS: FINISH - FAST TIME - 3 DATA CORES",1,amber);
 center(233,"X BACK",1,teal);
}
static int exit_cb(int a,int b,void*c){(void)a;(void)b;(void)c;sceKernelExitGame();return 0;}
static int callback_thread(SceSize args,void*arg){(void)args;(void)arg;int cb=sceKernelCreateCallback("Exit",exit_cb,0);sceKernelRegisterExitCallback(cb);sceKernelSleepThreadCB();return 0;}
enum{MENU,PLAY,PAUSE,FAIL,COMPLETE,FINISH,HELP,INTRO};
int main(int argc,char**argv){
 if(argc>0&&argv&&argv[0]){
  char appdir[256];size_t n=strlen(argv[0]);
  if(n<sizeof appdir){memcpy(appdir,argv[0],n+1);char*slash=strrchr(appdir,'/');if(slash){*slash=0;if(strchr(appdir,':'))chdir(appdir);}}
 }
 int tid=sceKernelCreateThread("ExitThread",callback_thread,0x11,0x2000,0,0);if(tid>=0)sceKernelStartThread(tid,0,0);
 sceCtrlSetSamplingCycle(0);sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);start_gu();
 const char*save="twinrelay.sav";Progress p;progress_load(save,&p);audio_start();audio_mute(p.mute);
 int level=0,state=(p.stars[0]||p.finished)?MENU:INTRO,frame=0,sub=0,save_error=0,selected=0;
 Level l;Game g;Bot previous[2];level_load(level,&l);game_reset(&g,&l);memcpy(previous,g.b,sizeof previous);unsigned old=0,pending_a=0,pending_b=0;
 for(;;){
  SceCtrlData pad;sceCtrlReadBufferPositive(&pad,1);unsigned keys=pad.Buttons,pressed=keys&~old;old=keys;
  if(pressed&PSP_CTRL_SELECT)break;
  int restart=0;
  if(state==INTRO){if(pressed&(PSP_CTRL_CROSS|PSP_CTRL_START))state=MENU;}
  else if(state==MENU){
   int next=level;if(pressed&PSP_CTRL_LEFT)next--;if(pressed&PSP_CTRL_RIGHT)next++;if(pressed&PSP_CTRL_UP)next-=6;if(pressed&PSP_CTRL_DOWN)next+=6;
   if(next>=0&&next<=p.unlocked&&next!=level){level=next;audio_fx(0);}
   if(pressed&PSP_CTRL_LTRIGGER){p.solo=!p.solo;save_error=!progress_save(save,&p);}
   if(pressed&PSP_CTRL_RTRIGGER){p.mute=!p.mute;audio_mute(p.mute);save_error=!progress_save(save,&p);}
   if(pressed&PSP_CTRL_TRIANGLE)state=HELP;
   if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS)){level_load(level,&l);restart=1;}
  }else if(state==HELP){if(pressed&(PSP_CTRL_CROSS|PSP_CTRL_CIRCLE|PSP_CTRL_START))state=MENU;}
  else if(state==PLAY){
   if(pressed&PSP_CTRL_START)state=PAUSE;
   else{
    if(p.solo&&(pressed&(PSP_CTRL_LTRIGGER|PSP_CTRL_RTRIGGER))){selected^=1;pending_a=pending_b=0;audio_fx(0);}
    if(pressed&PSP_CTRL_CROSS){if(p.solo&&selected)pending_b=JUMP;else pending_a=JUMP;}
    if(!p.solo&&(pressed&PSP_CTRL_CIRCLE))pending_b=JUMP;
    if(++sub>=STEP_FRAMES){
     sub=0;unsigned a=pending_a,b=pending_b;pending_a=pending_b=0;
     unsigned common=0;
     if(keys&PSP_CTRL_LEFT)common|=LEFT;
     if(keys&PSP_CTRL_RIGHT)common|=RIGHT;
     if(keys&PSP_CTRL_CROSS)common|=JUMP;
     if(p.solo){if(selected)b|=common;else a|=common;}
     else {a|=common;if(pad.Lx<75||keys&PSP_CTRL_SQUARE)b|=LEFT;if(pad.Lx>180||keys&PSP_CTRL_TRIANGLE)b|=RIGHT;if(keys&PSP_CTRL_CIRCLE)b|=JUMP;}
     unsigned latch=g.latched,core=g.cores;memcpy(previous,g.b,sizeof previous);game_step(&g,&l,a,b);
     if(g.dead){state=FAIL;audio_fx(3);}
     else if(g.won){progress_record(&p,level,&g,&l);save_error=!progress_save(save,&p);state=level==LEVEL_COUNT-1?FINISH:COMPLETE;audio_fx(2);}
     else if(latch!=g.latched||core!=g.cores)audio_fx(1);
     else if(g.b[0].y<previous[0].y||g.b[1].y<previous[1].y)audio_fx(0);
    }
   }
  }else if(state==PAUSE){
   if(pressed&PSP_CTRL_START)state=PLAY;
   if(pressed&PSP_CTRL_TRIANGLE)state=MENU;
   if(pressed&PSP_CTRL_CROSS)restart=1;
  }else if(state==FAIL){
   if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS))restart=1;
   if(pressed&PSP_CTRL_TRIANGLE)state=MENU;
  }else if(state==COMPLETE){
   if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS)){level++;level_load(level,&l);restart=1;}
   if(pressed&PSP_CTRL_TRIANGLE)state=MENU;
  }else if(state==FINISH){if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS|PSP_CTRL_TRIANGLE))state=MENU;}
  if(restart){game_reset(&g,&l);memcpy(previous,g.b,sizeof previous);state=PLAY;sub=0;selected=0;pending_a=pending_b=0;audio_fx(0);}
  sceGuStart(GU_DIRECT,list);sceGuClearColor(RGB(9,17,27));sceGuClear(GU_COLOR_BUFFER_BIT);
  if(state==INTRO)splash(frame,0,&p);
  else if(state==FINISH)splash(frame,1,&p);
  else if(state==MENU)draw_menu(&p,level,frame,save_error);
  else if(state==HELP){backdrop(0,frame);tutorial(p.solo,frame);}
  else{
   draw_game(&g,&l,level,frame,previous,sub,selected,p.solo);
   if(state==PAUSE)overlay("PAUSED","START RESUME - X RESTART - TRI MENU",teal);
   if(state==FAIL)overlay("SIGNAL LOST","X RETRY - TRI MENU",RGB(237,117,107));
   if(state==COMPLETE){
    overlay("RELAY COMPLETE",save_error?"SAVE FAILED - X CONTINUE - TRI MENU":"X NEXT - TRI MENU",amber);
    int stars=game_stars(&g,&l);for(int i=0;i<3;i++)star(219+i*18,127,i<stars,amber);
    char line[52];snprintf(line,sizeof line,"TIME %02d.%01d   DATA %d/3",g.ticks/10,g.ticks%10,cores(g.cores));center(167,line,1,pale);
   }
  }
  sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuSwapBuffers();frame++;
 }
 audio_stop();sceGuTerm();sceKernelExitGame();return 0;
}
