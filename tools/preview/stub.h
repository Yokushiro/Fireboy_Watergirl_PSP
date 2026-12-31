#ifndef STUB_H
#define STUB_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define PSP_MODULE_INFO(...)
#define PSP_MAIN_THREAD_ATTR(...)
#define PSP_THREAD_ATTR_USER 0
#define PSP_THREAD_ATTR_VFPU 0
#define GU_DIRECT 0
#define GU_PSM_8888 0
#define GU_SCISSOR_TEST 0
#define GU_DEPTH_TEST 0
#define GU_TEXTURE_2D 0
#define GU_CULL_FACE 0
#define GU_TRUE 0
#define GU_SPRITES 0
#define GU_COLOR_8888 0
#define GU_VERTEX_16BIT 0
#define GU_TRANSFORM_2D 0
#define GU_COLOR_BUFFER_BIT 0
#define PSP_CTRL_MODE_ANALOG 0
#define PSP_CTRL_SELECT 1
#define PSP_CTRL_START 2
#define PSP_CTRL_LEFT 4
#define PSP_CTRL_RIGHT 8
#define PSP_CTRL_UP 16
#define PSP_CTRL_DOWN 32
#define PSP_CTRL_CROSS 64
#define PSP_CTRL_CIRCLE 128
#define PSP_CTRL_SQUARE 256
#define PSP_CTRL_TRIANGLE 512
#define PSP_CTRL_LTRIGGER 1024
#define PSP_CTRL_RTRIGGER 2048
typedef size_t SceSize;
typedef struct {unsigned Buttons;unsigned char Lx;} SceCtrlData;
typedef struct {unsigned c;short x,y,z;} PV;
static unsigned char pixels[272][480][3];static PV pv[2];
static void* sceGuGetMemory(size_t n){(void)n;return pv;}
static int sceGuDrawArray(int a,int b,int c,void*d,void*e){(void)a;(void)b;(void)c;(void)d;(void)e;unsigned cc=pv[0].c;for(int y=pv[0].y;y<pv[1].y;y++)for(int x=pv[0].x;x<pv[1].x;x++)if(x>=0&&x<480&&y>=0&&y<272){pixels[y][x][0]=cc;pixels[y][x][1]=cc>>8;pixels[y][x][2]=cc>>16;}return 0;}
#define sceGuInit(...) 0
#define sceGuStart(...) 0
#define sceGuDrawBuffer(...) 0
#define sceGuDispBuffer(...) 0
#define sceGuOffset(...) 0
#define sceGuViewport(...) 0
#define sceGuScissor(...) 0
#define sceGuEnable(...) 0
#define sceGuDisable(...) 0
#define sceGuFinish(...) 0
#define sceGuSync(...) 0
#define sceDisplayWaitVblankStart(...) 0
#define sceGuDisplay(...) 0
#define sceGuClearColor(...) 0
#define sceGuClear(...) 0
#define sceGuSwapBuffers(...) 0
#define sceGuTerm(...) 0
#define sceKernelExitGame(...) 0
#define sceKernelCreateCallback(...) 0
#define sceKernelRegisterExitCallback(...) 0
#define sceKernelSleepThreadCB(...) 0
#define sceKernelCreateThread(...) 0
#define sceKernelStartThread(...) 0
#define sceCtrlSetSamplingCycle(...) 0
#define sceCtrlSetSamplingMode(...) 0
static int sceCtrlReadBufferPositive(SceCtrlData*p,int n){(void)n;p->Buttons=0;p->Lx=128;return 0;}
#endif
