#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>

PSP_MODULE_INFO("FireboyWatergirlDemo", 0, 0, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

#define COLOR_TEXT  0xFFFFFFFF
#define COLOR_FIRE  0xFF3977F4
#define COLOR_WATER 0xFFE7A83C
#define COLOR_STONE 0xFF586D78
#define COLOR_GOLD  0xFF42D8F4

typedef struct {
    float x, y, vx, vy;
    int grounded;
} Player;

static Player fireboy;
static Player watergirl;
static int won;

static void reset_game(void) {
    fireboy = (Player){48.0f, 204.0f, 0.0f, 0.0f, 0};
    watergirl = (Player){91.0f, 204.0f, 0.0f, 0.0f, 0};
    won = 0;
}

static void update_player(Player *p, int left, int right, int jump) {
    const float speed = 2.2f;
    const float gravity = 0.34f;

    if (left) p->vx = -speed;
    else if (right) p->vx = speed;
    else p->vx *= 0.72f;

    if (jump && p->grounded) {
        p->vy = -6.4f;
        p->grounded = 0;
    }

    p->vy += gravity;
    if (p->vy > 7.0f) p->vy = 7.0f;
    p->x += p->vx;
    p->y += p->vy;

    if (p->x < 0.0f) p->x = 0.0f;
    if (p->x > 464.0f) p->x = 464.0f;
    if (p->y >= 204.0f) {
        p->y = 204.0f;
        p->vy = 0.0f;
        p->grounded = 1;
    }
    if (p->y < 24.0f) {
        p->y = 24.0f;
        p->vy = 0.0f;
    }
}

static void draw_player(const Player *p, unsigned int color) {
    pspDebugScreenSetTextColor(color);
    pspDebugScreenSetXY((int)(p->x / 8.0f), (int)(p->y / 8.0f));
    pspDebugScreenPrintf("@");
}

static void draw_scene(void) {
    pspDebugScreenClear();

    pspDebugScreenSetTextColor(0xFFB7C7D0);
    pspDebugScreenSetXY(0, 0);
    pspDebugScreenPrintf("FIREBOY & WATERGIRL - PSP DEMO");

    pspDebugScreenSetTextColor(COLOR_TEXT);
    pspDebugScreenSetXY(0, 2);
    pspDebugScreenPrintf("D-PAD: Fireboy   ANALOG: Watergirl");
    pspDebugScreenSetXY(0, 3);
    pspDebugScreenPrintf("X: Fire jump   O: Water jump   START: reset");
    pspDebugScreenSetXY(0, 4);
    pspDebugScreenPrintf("SELECT: quit");

    pspDebugScreenSetTextColor(COLOR_STONE);
    pspDebugScreenSetXY(0, 7);
    pspDebugScreenPrintf("############################################################");
    pspDebugScreenSetXY(0, 20);
    pspDebugScreenPrintf("############################################################");

    pspDebugScreenSetTextColor(COLOR_GOLD);
    pspDebugScreenSetXY(19, 15);
    pspDebugScreenPrintf("*");
    pspDebugScreenSetXY(42, 15);
    pspDebugScreenPrintf("*");

    pspDebugScreenSetTextColor(COLOR_TEXT);
    pspDebugScreenSetXY(53, 18);
    pspDebugScreenPrintf("[EXIT]");

    draw_player(&fireboy, COLOR_FIRE);
    draw_player(&watergirl, COLOR_WATER);

    pspDebugScreenSetTextColor(COLOR_TEXT);
    pspDebugScreenSetXY(0, 23);
    pspDebugScreenPrintf("Prototype only: original level data is not integrated yet");

    if (won) {
        pspDebugScreenSetTextColor(COLOR_GOLD);
        pspDebugScreenSetXY(10, 12);
        pspDebugScreenPrintf("DEMO COMPLETE! Both heroes reached the exit.");
    }
}

int main(void) {
    SceCtrlData pad;

    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);
    reset_game();

    for (;;) {
        sceCtrlReadBufferPositive(&pad, 1);
        if (pad.Buttons & PSP_CTRL_SELECT) break;
        if (pad.Buttons & PSP_CTRL_START) reset_game();

        if (!won) {
            update_player(&fireboy,
                !!(pad.Buttons & PSP_CTRL_LEFT),
                !!(pad.Buttons & PSP_CTRL_RIGHT),
                !!(pad.Buttons & PSP_CTRL_CROSS));

            {
                int analog_x = (int)pad.Lx - 128;
                update_player(&watergirl, analog_x < -24, analog_x > 24,
                    !!(pad.Buttons & PSP_CTRL_CIRCLE));
            }

            if (fireboy.x > 420.0f && watergirl.x > 420.0f) won = 1;
        }

        draw_scene();
        sceDisplayWaitVblankStart();
    }

    sceKernelExitGame();
    return 0;
}
