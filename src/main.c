#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspctrl.h>
#include <pspge.h>
#include <math.h>
#include <stdio.h>

PSP_MODULE_INFO("FireboyWatergirl",0,1,0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
#define W 480
#define H 272
#define BW 512
#define MAXV 4096
typedef struct { unsigned int c; float x,y,z; } V;
typedef struct { float x,y,w,h; } R;
typedef struct { float x,y,vx,vy; int ground,alive; } P;
typedef struct { float x,y; int taken; } G;
static unsigned int __attribute__((aligned(16))) list[262144];
static unsigned int __attribute__((aligned(16))) forestTile[32*32];
static int tileLoaded=0;
typedef struct { float u,v; unsigned int c; float x,y,z; } TV;
static TV __attribute__((aligned(16))) tileVerts[4];
static V __attribute__((aligned(16))) v[MAXV];
static int n,scene=0,gems=0,gate=0;
static SceCtrlData pad,old;
static P fire,water;
static const R plats[]={{0,250,480,22},{0,205,112,12},{154,205,112,12},{310,205,170,12},{72,160,116,10},{232,160,112,10},{368,118,112,10},{0,118,76,10},{145,82,112,10},{286,82,92,10}};
static const R pools[]={{112,238,42,12},{266,238,44,12}},lava[]={{188,238,42,12}};
static const R plate={226,194,20,11},door={390,118,9,132};
static G ds[]={{55,184,0},{181,139,0},{286,139,0},{418,96,0},{330,61,0},{92,139,0}};
#define NP (sizeof(plats)/sizeof(plats[0]))
#define NG (sizeof(ds)/sizeof(ds[0]))
static unsigned int C(int r,int g,int b,int a){return (a<<24)|(b<<16)|(g<<8)|r;}
static void vert(float x,float y,unsigned int c){if(n<MAXV){v[n].c=c;v[n].x=x;v[n].y=y;v[n++].z=0;}}
static void rect(float x,float y,float w,float h,unsigned int c){vert(x,y,c);vert(x+w,y,c);vert(x+w,y+h,c);vert(x,y,c);vert(x+w,y+h,c);vert(x,y+h,c);}
static void circle(float x,float y,float r,unsigned int c){int i;for(i=0;i<12;i++){float a=i*6.2831853f/12,b=(i+1)*6.2831853f/12;vert(x,y,c);vert(x+cosf(a)*r,y+sinf(a)*r,c);vert(x+cosf(b)*r,y+sinf(b)*r,c);}}
static void flush(void){sceKernelDcacheWritebackRange(v,n*sizeof(V));sceGuDrawArray(GU_TRIANGLES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,n,0,v);n=0;}
static void loadTile(void){
 FILE *f=fopen("DATA/forest_tile.rgba","rb");
 if(!f)return;
 size_t got=fread(forestTile,1,sizeof(forestTile),f);fclose(f);
 /* The runtime texture is a fixed 32x32 RGBA8888 payload. Ignore any trailing bytes. */
 tileLoaded=(got>=sizeof(forestTile));
 if(tileLoaded)sceKernelDcacheWritebackRange(forestTile,sizeof(forestTile));
}
static void texturedRect(float x,float y,float w,float h){
 if(!tileLoaded){rect(x,y,w,h,C(57,73,91,255));return;}
 /* Preserve painter order: submit pending solid geometry before the textured quad. */
 if(n)flush();
 tileVerts[0]=(TV){0,0,0xffffffff,x,y,0};
 tileVerts[1]=(TV){w,0,0xffffffff,x+w,y,0};
 tileVerts[2]=(TV){0,h,0xffffffff,x,y+h,0};
 tileVerts[3]=(TV){w,h,0xffffffff,x+w,y+h,0};
 sceGuEnable(GU_TEXTURE_2D);
 sceGuTexMode(GU_PSM_8888,0,0,0);
 sceGuTexImage(0,32,32,32,forestTile);
 sceGuTexFunc(GU_TFX_REPLACE,GU_TCC_RGBA);
 sceGuTexFilter(GU_NEAREST,GU_NEAREST);
 sceGuTexWrap(GU_REPEAT,GU_REPEAT);
 sceKernelDcacheWritebackRange(tileVerts,sizeof(tileVerts));
 sceGuDrawArray(GU_TRIANGLE_STRIP,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,4,0,tileVerts);
 sceGuDisable(GU_TEXTURE_2D);
}
static int hit(float x,float y,float w,float h,R b){return x<b.x+b.w&&x+w>b.x&&y<b.y+b.h&&y+h>b.y;}
static void reset(void){fire=(P){24,226,0,0,0,1};water=(P){48,226,0,0,0,1};gems=0;gate=0;for(int i=0;i<NG;i++)ds[i].taken=0;}
static void update(P*p,int l,int r,int j,int f){
 float oy=p->y;if(!p->alive)return;
 if(l)p->vx=-2.25f;else if(r)p->vx=2.25f;else p->vx*=.72f;
 if(j&&p->ground){p->vy=-6.8f;p->ground=0;}
 p->vy+=.34f;if(p->vy>7.5f)p->vy=7.5f;p->x+=p->vx;
 if(p->x<0)p->x=0;if(p->x>466)p->x=466;
 for(int i=0;i<NP;i++)if(hit(p->x,p->y,14,22,plats[i])){if(p->vx>0)p->x=plats[i].x-14;else if(p->vx<0)p->x=plats[i].x+plats[i].w;}
 p->y+=p->vy;p->ground=0;
 if(p->vy>=0){for(int i=0;i<NP;i++){R b=plats[i];if(p->x+14>b.x&&p->x<b.x+b.w&&oy+22<=b.y+3&&p->y+22>=b.y){p->y=b.y-22;p->vy=0;p->ground=1;}}}
 else {for(int i=0;i<NP;i++){R b=plats[i];if(p->x+14>b.x&&p->x<b.x+b.w&&oy>=b.y+b.h-2&&p->y<=b.y+b.h){p->y=b.y+b.h;p->vy=0;}}}
 if(p->y>H+30)p->alive=0;
 for(int i=0;i<2;i++)if(hit(p->x,p->y,14,22,pools[i])&&f)p->alive=0;
 if(hit(p->x,p->y,14,22,lava[0])&&!f)p->alive=0;
 if(!gate&&hit(p->x,p->y,14,22,door)){if(p->vx>0)p->x=door.x-14;else if(p->vx<0)p->x=door.x+door.w;}
}
static void player(P*p,int f){if(!p->alive)return;unsigned int b=f?C(246,91,47,255):C(65,174,245,255),s=f?C(171,43,30,255):C(35,104,181,255);rect(p->x+2,p->y+8,10,13,b);rect(p->x+1,p->y+16,5,6,s);rect(p->x+8,p->y+16,5,6,s);circle(p->x+7,p->y+6,6.5f,b);circle(p->x+5,p->y+5,1,C(255,255,255,255));circle(p->x+9,p->y+5,1,C(255,255,255,255));}
static void level(void){
 rect(0,0,W,H,C(17,28,48,255));rect(0,36,480,2,C(31,51,75,255));rect(18,42,58,66,C(23,39,62,255));rect(402,30,54,78,C(23,39,62,255));
 for(int i=0;i<NP;i++){R b=plats[i];texturedRect(b.x,b.y,b.w,b.h);rect(b.x,b.y,b.w,2,C(112,139,158,255));}
 for(int i=0;i<2;i++){R b=pools[i];rect(b.x,b.y,b.w,b.h,C(31,130,220,255));rect(b.x+3,b.y+2,b.w-6,2,C(115,214,255,255));}
 rect(lava[0].x,lava[0].y,lava[0].w,lava[0].h,C(211,67,30,255));rect(plate.x,plate.y,plate.w,plate.h,gate?C(76,210,125,255):C(191,157,61,255));
 if(!gate)rect(door.x,door.y,door.w,door.h,C(193,190,173,255));
 rect(444,218,25,32,C(64,154,103,255));rect(449,224,15,20,C(143,232,169,255));
 for(int i=0;i<NG;i++)if(!ds[i].taken){float x=ds[i].x,y=ds[i].y;vert(x,y-6,C(80,239,231,255));vert(x+6,y,C(80,239,231,255));vert(x,y+6,C(80,239,231,255));vert(x,y-6,C(80,239,231,255));vert(x,y+6,C(80,239,231,255));vert(x-6,y,C(80,239,231,255));}
 player(&fire,1);player(&water,0);rect(12,10,110,5,C(47,65,88,255));for(int i=0;i<gems;i++)rect(130+i*9,10,5,5,C(80,239,231,255));flush();
}
static void overlay(int mode){
 rect(58,72,364,124,C(8,15,29,235));rect(58,72,364,3,C(84,157,205,255));
 rect(112,96,20,20,C(246,91,47,255));circle(139,106,11,C(65,174,245,255));
 if(mode==0){rect(190,104,154,5,C(240,245,250,255));rect(190,116,112,4,C(246,91,47,255));rect(190,137,154,3,C(164,184,204,255));rect(190,151,94,3,C(164,184,204,255));}
 else if(mode==4){rect(190,104,154,5,C(240,245,250,255));rect(190,119,96,4,C(246,191,74,255));rect(190,139,154,3,C(164,184,204,255));rect(190,153,118,3,C(164,184,204,255));}
 else if(mode==2){rect(190,105,110,5,C(255,104,76,255));rect(190,122,154,3,C(240,245,250,255));rect(190,138,84,3,C(240,245,250,255));}
 else {rect(190,105,125,5,C(93,232,157,255));rect(190,122,154,3,C(240,245,250,255));rect(190,138,112,3,C(240,245,250,255));}flush();
}
static void gu_init(void){
 sceGuInit();sceGuStart(GU_DIRECT,list);sceGuDrawBuffer(GU_PSM_5650,(void*)0,BW);sceGuDispBuffer(W,H,(void*)0x88000,BW);sceGuDepthBuffer((void*)0x110000,BW);
 sceGuOffset(2048-W/2,2048-H/2);sceGuViewport(2048,2048,W,H);sceGuScissor(0,0,W,H);sceGuEnable(GU_SCISSOR_TEST);sceGuDisable(GU_DEPTH_TEST);sceGuDisable(GU_CULL_FACE);sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuDisplay(GU_TRUE);
}
int main(void){
 loadTile();sceCtrlSetSamplingCycle(0);sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);gu_init();reset();
 for(;;){
  sceCtrlReadBufferPositive(&pad,1);if(pad.Buttons&PSP_CTRL_SELECT)break;
  if((pad.Buttons&PSP_CTRL_START)&&!(old.Buttons&PSP_CTRL_START)){if(scene==0)scene=1;else if(scene==1)scene=4;else if(scene==4)scene=1;else{scene=1;reset();}}
  if(scene==0&&(pad.Buttons&PSP_CTRL_CROSS))scene=1;
  if(scene==1){
   int ax=(int)pad.Lx-128;
   /* Jump is edge-triggered: holding a button must not auto-hop on landing. */
   int fireJump=(pad.Buttons&PSP_CTRL_CROSS)&&!(old.Buttons&PSP_CTRL_CROSS);
   int waterJump=(pad.Buttons&PSP_CTRL_CIRCLE)&&!(old.Buttons&PSP_CTRL_CIRCLE);
   update(&fire,!!(pad.Buttons&PSP_CTRL_LEFT),!!(pad.Buttons&PSP_CTRL_RIGHT),fireJump,1);
   update(&water,ax< -22,ax>22,waterJump,0);
   /* The cooperation plate requires both characters to stand on it together. */
   if(hit(fire.x,fire.y,14,22,plate)&&hit(water.x,water.y,14,22,plate))gate=1;
   for(int i=0;i<NG;i++)if(!ds[i].taken){float dx=fire.x+7-ds[i].x,dy=fire.y+10-ds[i].y,ex=water.x+7-ds[i].x,ey=water.y+10-ds[i].y;if(dx*dx+dy*dy<225||ex*ex+ey*ey<225){ds[i].taken=1;gems++;}}
   if(!fire.alive||!water.alive)scene=2;
   if(gate&&hit(fire.x,fire.y,14,22,(R){438,218,34,32})&&hit(water.x,water.y,14,22,(R){438,218,34,32}))scene=3;
  }
  if(scene==4&&(pad.Buttons&PSP_CTRL_CROSS)&&!(old.Buttons&PSP_CTRL_CROSS))scene=1;
  if((scene==2||scene==3)&&(pad.Buttons&PSP_CTRL_CROSS)&&!(old.Buttons&PSP_CTRL_CROSS)){scene=1;reset();}
  sceGuStart(GU_DIRECT,list);sceGuClearColor(C(17,28,48,255));sceGuClear(GU_COLOR_BUFFER_BIT);
  level();if(scene==0)overlay(0);else if(scene==2)overlay(2);else if(scene==3)overlay(3);else if(scene==4)overlay(4);
  sceGuFinish();sceGuSync(0,0);sceDisplayWaitVblankStart();sceGuSwapBuffers();old=pad;
 }
 sceGuTerm();sceKernelExitGame();return 0;
}
