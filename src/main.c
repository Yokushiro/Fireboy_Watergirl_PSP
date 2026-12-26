#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <stdlib.h>
#include <string.h>

PSP_MODULE_INFO("FireboyWatergirlDemo", 0, 0, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define WHITE 0xFFFFFFFF
#define BLACK 0xFF101820
#define FIRE  0xFF3977F4
#define WATER 0xFFE7A83C
#define STONE 0xFF586D78
#define GOLD  0xFF42D8F4

typedef struct { float x, y, vx, vy; int grounded; } Player;
static Player fireboy = {48, 204, 0, 0, 0};
static Player watergirl = {91, 204, 0, 0, 0};
static int crystals = 0, won = 0;

static void rect(int x, int y, int w, int h, unsigned int color) {
    for (int yy = y; yy < y+h; ++yy)
        for (int xx = x; xx < x+w; ++xx)
            pspDebugScreenSetXY(xx/8, yy/8), pspDebugScreenSetTextColor(color), pspDebugScreenPrintf(" ");
}

static void draw_player(const Player *p, const char *name, unsigned int color) {
    pspDebugScreenSetTextColor(color);
    pspDebugScreenSetXY((int)p->x/8, (int)p->y/8);
    pspDebugScreenPrintf("@");
}

static void draw_scene(void) {
    pspDebugScreenSetTextColor(0xFFB7C7D0);
    pspDebugScreenSetXY(0,0);
    pspDebugScreenPrintf("FIREBOY & WATERGIRL - PSP DEMO");
    pspDebugScreenSetTextColor(WHITE);
    pspDebugScreenSetXY(0,2);
    pspDebugScreenPrintf("D-PAD: Fireboy   Analog: Watergirl");
    pspDebugScreenSetXY(0,3);
    pspDebugScreenPrintf("X: Fire jump   O: Water jump   START: reset");
    pspDebugScreenSetTextColor(STONE);
    pspDebugScreenSetXY(0,7);
    pspDebugScreenPrintf("############################################################");
    pspDebugScreenSetXY(0,20);
    pspDebugScreenPrintf("############################################################");
    pspDebugScreenSetTextColor(GOLD);
    pspDebugScreenSetXY(19,15);
    pspDebugScreenPrintf("*");
    pspDebugScreenSetXY(42,15);
    pspDebugScreenPrintf("*");
    pspDebugScreenSetTextColor(WHITE);
    pspDebugScreenSetXY(53,18);
    pspDebugScreenPrintf("[EXIT]");
    draw_player(&fireboy, "F", FIRE);
    draw_player(&watergirl, "W", WATER);
    pspDebugScreenSetTextColor(WHITE);
    pspDebugScreenSetXY(0,23);
    pspDebugScreenPrintf("Prototype build: native PSP controls / physics test");
}

static void reset_game(void) {
    fireboy = (Player){48, 204, 0, 0, 0};
    watergirl = (Player){91, 204, 0, 0, 0};
    crystals = 0; won = 0;
}

static void update_player(Player *p, int left, int right, int jump) {
    const float speed = 2.2f, gravity = 0.34f;
    if (left) p->vx = -speed;
    else if (right) p->vx = speed;
    else p->vx *= 0.72f;
    if (jump && p->grounded) { p->vy = -6.4f; p->grounded = 0; }
    p->vy += gravity;
    if (p->vy > 7.0f) p->vy = 7.0f;
    p->x += p->vx; p->y += p->vy;
    if (p->x < 0) p->x = 0;
    if (p->x > 464) p->x = 464;
    if (p->y >= 204) { p->y = 204; p->vy = 0; p->grounded = 1; }
    if (p->y < 24) { p->y = 24; p->vy = 0; }
}

int main(void) {
    pspDebugScreenInit();
    pspDebugScreenClear();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    SceCtrlData pad;
    while (1) {
        sceCtrlReadBufferPositive(&pad, 1);
        if (pad.Buttons & PSP_CTRL_START) reset_game();
        if (pad.Buttons & PSP_CTRL_SELECT) break;

        update_player(&fireboy,
            !!(pad.Buttons & PSP_CTRL_LEFT), !!(pad.Buttons & PSP_CTRL_RIGHT),
            !!(pad.Buttons & PSP_CTRL_CROSS));
        int ax = (int)pad.Lx - 128;
        update_player(&watergirl, ax < -24, ax > 24,
            !!(pad.Buttons & PSP_CTRL_CIRCLE));

        if (fireboy.x > 420 && watergirl.x > 420) won = 1;
        pspDebugScreenClear();
        draw_scene();
        if (won) {
            pspDebugScreenSetTextColor(GOLD);
            pspDebugScreenSetXY(16,12);
            pspDebugScreenPrintf("DEMO COMPLETE! Both heroes reached the exit.");
        }
        sceDisplayWaitVblankStart();
    }
    sceKernelExitGame();
    return 0;
}
