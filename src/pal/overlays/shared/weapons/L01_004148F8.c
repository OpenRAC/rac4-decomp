/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"

typedef struct Sub {
    s16 scoped;
    u8 _p2[2];
    f32 x4;
    f32 wide_angle;
    f32 zoom_angle;
    s32 x10;
    s32 x14;
    f32 x18;
    f32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    u8 x2C;
    u8 x2D;
    s16 x2E;
    s32 x30;
    u8 _p34[2];
    u8 x36;
    u8 x37;
    u8 _p38[4];
    u8 x3C;
    u8 x3D;
} Sub;

typedef struct Moby {
    u8 _p0[0xAC];
    Sub *xAC;
} Moby;

typedef struct Player Player;
typedef struct PVTable {
    u8 _p0[0x4C];
    s32 (*x4C)(Player *);
} PVTable;

struct Player {
    u8 _p0[0x14];
    PVTable *vt;
    u8 _p18[0x266D - 0x18];
    u8 x266D;
};

/* Keep the retail gp-relative addresses. The strong definitions are in src/pal/overlays/shared/weapons/L01_00414558.c. */
f32 D_L01_00221070[4] __attribute__((weak)) = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_L01_00221080[4] __attribute__((weak)) = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_L01_00221090[4] __attribute__((weak)) = {0.0f, 0.0f, 0.0f, 0.0f};
f32 D_L01_002210A0[4] __attribute__((weak)) = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_L01_00222930[4];
extern f32 D_L01_00222940[4];
extern f32 D_L01_00222950[4];
extern f32 D_L01_00222960[4];
extern f32 D_0023FFF0[];

extern void moby_set_state(void *o, u8 state, s32 type);
extern f32 func_00454208(f32, f32);

// Sets state 2 on moby and resets its sub-state at moby->xAC; if p's byte 0x266D is set, copies entry hero->vt->x4C(hero) of D_L01_00222940/50/60/30 back into D_L01_00221070/80/90/A0.
void func_L01_004148F8__pal(Moby *moby, Player *hero)
{
    Sub *pvars = moby->xAC;
    f32 wide_angle;
    s32 view;

    moby_set_state(moby, 2, -1);
    pvars->scoped = 0;
    pvars->x4 = 0.36666667f;
    wide_angle = func_00454208(1.0f, D_0023FFF0[0]);
    wide_angle = wide_angle + wide_angle;
    pvars->x2D = 1;
    pvars->wide_angle = wide_angle;
    pvars->x36 = 0;
    pvars->zoom_angle = wide_angle + (0.17453292f - wide_angle) * 0.25f;
    if (hero->x266D != 0) {
        view = hero->vt->x4C(hero);
        D_L01_00221070[view] = D_L01_00222940[view];
        D_L01_00221080[view] = D_L01_00222950[view];
        D_L01_00221090[view] = D_L01_00222960[view];
        D_L01_002210A0[view] = D_L01_00222930[view];
    }
    pvars->x37 = 0;
    pvars->x18 = 1.0f;
    pvars->x1C = 1.0f;
    pvars->x20 = -1;
    pvars->x24 = 0;
    pvars->x28 = -1;
    pvars->x2C = 0;
    pvars->x2E = 0;
    pvars->x30 = 0;
    pvars->x10 = 0;
    pvars->x14 = 0;
    pvars->x3C = 0;
    pvars->x3D = 0;
}
