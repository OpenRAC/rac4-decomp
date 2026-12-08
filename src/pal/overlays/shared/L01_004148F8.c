/* cflags: -G16 */
#include "common.h"

typedef struct Sub {
    s16 x0;
    u8 _p2[2];
    f32 x4;
    f32 x8;
    f32 xC;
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

/* Keep the retail gp-relative addresses. The strong definitions are in src/pal/overlays/shared/L01_00414558.c. */
f32 D_L01_00221070[4] __attribute__((weak)) = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_L01_00221080[4] __attribute__((weak)) = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_L01_00221090[4] __attribute__((weak)) = {0.0f, 0.0f, 0.0f, 0.0f};
f32 D_L01_002210A0[4] __attribute__((weak)) = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_L01_00222930[4];
extern f32 D_L01_00222940[4];
extern f32 D_L01_00222950[4];
extern f32 D_L01_00222960[4];
extern f32 D_0023FFF0[];

extern void func_00473A88(void *o, u8 state, s32 type);
extern f32 func_00454208(f32, f32);

// Sets state 2 on m and resets its sub-state at m->xAC; if p's byte 0x266D is set, copies entry p->vt->x4C(p) of D_L01_00222940/50/60/30 back into D_L01_00221070/80/90/A0.
void func_L01_004148F8__pal(Moby *m, Player *p)
{
    Sub *s = m->xAC;
    f32 a;
    s32 i;

    func_00473A88(m, 2, -1);
    s->x0 = 0;
    s->x4 = 0.36666667f;
    a = func_00454208(1.0f, D_0023FFF0[0]);
    a = a + a;
    s->x2D = 1;
    s->x8 = a;
    s->x36 = 0;
    s->xC = a + (0.17453292f - a) * 0.25f;
    if (p->x266D != 0) {
        i = p->vt->x4C(p);
        D_L01_00221070[i] = D_L01_00222940[i];
        D_L01_00221080[i] = D_L01_00222950[i];
        D_L01_00221090[i] = D_L01_00222960[i];
        D_L01_002210A0[i] = D_L01_00222930[i];
    }
    s->x37 = 0;
    s->x18 = 1.0f;
    s->x1C = 1.0f;
    s->x20 = -1;
    s->x24 = 0;
    s->x28 = -1;
    s->x2C = 0;
    s->x2E = 0;
    s->x30 = 0;
    s->x10 = 0;
    s->x14 = 0;
    s->x3C = 0;
    s->x3D = 0;
}
