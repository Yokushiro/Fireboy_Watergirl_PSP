#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <pspaudio.h>
#include <pspge.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
PSP_MODULE_INFO("Twin Relay",0,1,0);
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
static void backdrop(void){
 for(int x=0;x<480;x+=40){rect(x,26,38,240,RGB(14,24,36));rect(x+38,26,2,240,RGB(27,42,54));}
 for(int y=40;y<260;y+=40){rect(0,y,480,1,RGB(28,40,52));}
}
static void bot(int i,int x,int y,int tick){
 unsigned c=i?teal:amber;unsigned shadow=RGB(7,15,24);x+=2;y+=2;
 if(i==0){rect(x,y+4,16,12,shadow);rect(x+1,y+3,14,12,c);rect(x+3,y+1,10,4,RGB(246,208,120));rect(x+3,y+6,10,4,shadow);rect(x+5,y+7,2,2,pale);rect(x+9,y+7,2,2,pale);rect(x+1,y+15,5,2,c);rect(x+10,y+15,5,2,c);}
 else{rect(x+5,y,6,2,c);rect(x+7,y-1,2,3,pale);rect(x+2,y+3,12,12,c);rect(x+4,y+5,8,5,shadow);rect(x+5,y+6,6,2,pale);rect(x+1,y+15,14,2,shadow);rect(x+4+tick%3,y+15,7,2,c);}
}
static void draw_game(Game*g,Level*l,int level,int frame){
 backdrop();
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int xx=x*20,yy=26+y*20;
  if(l->tiles[y][x]=='#'){rect(xx,yy,20,20,RGB(43,57,70));rect(xx,yy,20,3,RGB(77,102,118));rect(xx+3,yy+5,14,11,RGB(51,69,82));rect(xx+4,yy+6,2,2,RGB(119,143,148));}
  if(l->tiles[y][x]=='*'&&!(g->cores&(x==l->plate?1u:2u))){rect(xx+8,yy+5,4,10,pale);rect(xx+5,yy+8,10,4,pale);}
 }
 int px=l->plate*20;rect(px,26+11*20-3,20,3,gate_open(g,l)?teal:amber);
 int gx=l->gate*20;
 if(!gate_open(g,l)){rect(gx+4,26,12,220,RGB(48,70,90));for(int y=26;y<246;y+=20)rect(gx+4,y,12,3,amber);}
 else {rect(gx+4,26,12,5,teal);rect(gx+8,31,4,3,teal);}
 int rx=l->relay*20;rect(rx+3,26+10*20+7,14,13,RGB(46,66,79));rect(rx+7,26+10*20+9,6,6,g->latched?teal:dim);
 for(int i=0;i<2;i++){int x=l->exit[i]*20;unsigned c=i?teal:amber;rect(x+2,26+10*20,16,20,RGB(20,33,45));rect(x+2,26+10*20,2,20,c);rect(x+16,26+10*20,2,20,c);rect(x+2,26+10*20,16,2,c);}
 if(!g->dead)for(int i=0;i<2;i++)bot(i,g->b[i].x*20,26+g->b[i].y*20,frame/6);
 char s[48];snprintf(s,sizeof s,"%02d  %s",level+1,l->name);label(8,9,s,1,pale);
 label(286,9,g->latched?"RELAY ON":"RELAY OFF",1,g->latched?teal:dim);
 snprintf(s,sizeof s,"CORE %d-2",(g->cores&1?1:0)+(g->cores&2?1:0));label(418,9,s,1,pale);
}
static short __attribute__((aligned(64))) tones[4][1024];
static int chan=-1;
static void init_sound(void){
 chan=sceAudioChReserve(PSP_AUDIO_NEXT_CHANNEL,1024,PSP_AUDIO_FORMAT_MONO);
 for(int k=0;k<4;k++)for(int i=0;i<1024;i++){int period=(k==2?38:k==3?77:k==1?65:95);int v=((i%period)<period/2?1:-1)*((1024-i)*4);tones[k][i]=(short)v;}
}
static void beep(int k){if(chan>=0)sceAudioOutput(chan,0x5000,tones[k]);}
static int exit_cb(int a,int b,void*c){(void)a;(void)b;(void)c;sceKernelExitGame();return 0;}
static int callback_thread(SceSize args,void*arg){(void)args;(void)arg;int cb=sceKernelCreateCallback("Exit",exit_cb,0);sceKernelRegisterExitCallback(cb);sceKernelSleepThreadCB();return 0;}
enum{MENU,PLAY,PAUSE,FAIL,COMPLETE,FINISH};
static void overlay(const char *title,const char *detail){
 rect(32,74,416,124,RGB(9,17,27));rect(32,74,416,3,teal);center(88,title,3,pale);center(143,detail,1,dim);
}
int main(void){
 int tid=sceKernelCreateThread("ExitThread",callback_thread,0x11,0x1000,0,0);if(tid>=0)sceKernelStartThread(tid,0,0);
 sceCtrlSetSamplingCycle(0);sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);start_gu();init_sound();
 const char*save="twinrelay.sav";int unlocked=save_read(save),level=0,state=MENU,frame=0,sub=0,save_error=0;
 Level l;Game g;level_load(level,&l);game_reset(&g,&l);unsigned old=0,pending_a=0,pending_b=0;
 for(;;){
  SceCtrlData pad;sceCtrlReadBufferPositive(&pad,1);unsigned keys=pad.Buttons,pressed=keys&~old;old=keys;
  if(pressed&PSP_CTRL_SELECT)break;
  if(state==MENU){
   if((pressed&PSP_CTRL_LEFT)&&level>0)level--;
   if((pressed&PSP_CTRL_RIGHT)&&level<unlocked)level++;
   if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS)){level_load(level,&l);game_reset(&g,&l);state=PLAY;sub=0;pending_a=pending_b=0;beep(0);}
  } else if(state==PLAY){
   if(pressed&PSP_CTRL_START){state=PAUSE;}
   else{
    if(pressed&PSP_CTRL_CROSS)pending_a=JUMP;
    if(pressed&PSP_CTRL_CIRCLE)pending_b=JUMP;
    if(++sub>=7){sub=0;unsigned a=pending_a,b=pending_b;pending_a=pending_b=0;
     if(keys&PSP_CTRL_LEFT)a|=LEFT;if(keys&PSP_CTRL_RIGHT)a|=RIGHT;
     if(pad.Lx<75||keys&PSP_CTRL_SQUARE)b|=LEFT;if(pad.Lx>180||keys&PSP_CTRL_TRIANGLE)b|=RIGHT;
     // Holding jump permits repeated jumps; tap also works between ticks.
     if(keys&PSP_CTRL_CROSS)a|=JUMP;if(keys&PSP_CTRL_CIRCLE)b|=JUMP;
     int latch=g.latched;unsigned core=g.cores;game_step(&g,&l,a,b);
     if(g.dead){state=FAIL;beep(3);}else if(g.won){if(level+1>unlocked&&level+1<LEVEL_COUNT){unlocked=level+1;save_error=!save_write(save,unlocked);}state=level==LEVEL_COUNT-1?FINISH:COMPLETE;beep(2);}
     else if(latch!=g.latched||core!=g.cores)beep(1);
    }
   }
  }else if(state==PAUSE){
   if(pressed&PSP_CTRL_START)state=PLAY;
   if(pressed&PSP_CTRL_TRIANGLE){state=MENU;}
   if(pressed&PSP_CTRL_CROSS){game_reset(&g,&l);state=PLAY;sub=0;pending_a=pending_b=0;}
  }else if(state==FAIL){
   if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS)){game_reset(&g,&l);state=PLAY;sub=0;pending_a=pending_b=0;}
   if(pressed&PSP_CTRL_TRIANGLE)state=MENU;
  }else if(state==COMPLETE){
   if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS)){level++;level_load(level,&l);game_reset(&g,&l);state=PLAY;sub=0;pending_a=pending_b=0;}
   if(pressed&PSP_CTRL_TRIANGLE)state=MENU;
  }else if(state==FINISH){if(pressed&(PSP_CTRL_START|PSP_CTRL_CROSS|PSP_CTRL_TRIANGLE))state=MENU;}
  sceGuStart(GU_DIRECT,list);sceGuClearColor(RGB(9,17,27));sceGuClear(GU_COLOR_BUFFER_BIT);
  if(state==MENU){
   backdrop();rect(20,38,440,196,RGB(9,17,27));rect(20,38,440,3,teal);
   center(51,"TWIN RELAY",5,pale);center(95,"TWO MACHINES - ONE SIGNAL",1,dim);
   bot(0,206,113,frame/6);bot(1,258,113,frame/6);
   char line[52];Level preview;level_load(level,&preview);snprintf(line,sizeof line,"%02d - %s",level+1,preview.name);center(142,line,2,amber);
   snprintf(line,sizeof line,"UNLOCKED %d OF %d",unlocked+1,LEVEL_COUNT);center(165,line,1,dim);
   center(182,"DPAD LEFT RIGHT - CHOOSE    START - PLAY",1,pale);
   center(198,"ATLAS DPAD X    VOLT ANALOG O",1,pale);
   center(212,"ATLAS HOLDS PLATE - VOLT LOCKS RELAY",1,teal);
  }else{
   draw_game(&g,&l,level,frame);
   if(state==PAUSE)overlay("PAUSED","START RESUME - X RESTART - TRI MENU");
   if(state==FAIL)overlay("SIGNAL LOST","X RETRY - TRI MENU");
   if(state==COMPLETE)overlay("RELAY COMPLETE",save_error?"SAVE FAILED - X NEXT - TRI MENU":"X NEXT - TRI MENU");
   if(state==FINISH)overlay("CAMPAIGN COMPLETE","ALL 12 RELAYS ONLINE - X MENU");
  }
  sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuSwapBuffers();frame++;
 }
 if(chan>=0)sceAudioChRelease(chan);sceGuTerm();sceKernelExitGame();return 0;
}
