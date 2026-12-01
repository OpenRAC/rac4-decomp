/* cflags: -fno-thread-jumps */
#include "common.h"

typedef struct Sub {
    u8 _p0[4];
    f32 x4;
    u8 _p8[0x2C - 0x8];
    u8 x2C;
    u8 _p2D;
    s16 x2E;
    s32 x30;
} Sub;

typedef struct Moby {
    u8 _p0[0x31];
    u8 x31;
    u8 _p32[2];
    u16 x34;
    u8 _p36[0xAC - 0x36];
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
    u8 _p18[0x19FC - 0x18];
    s32 x19FC;
    u8 _p1A00[0x1A20 - 0x1A00];
    f32 x1A20;
    u8 _p1A24[0x2660 - 0x1A24];
    u8 x2660;
    u8 _p2661[0x266D - 0x2661];
    u8 x266D;
    u8 _p266E[0x2E10 - 0x266E];
    s32 x2E10;
};

extern s32 D_0038EB24[];
extern int D_00222BA4;
extern s32 *D_0021DE2C;
extern s32 D_0024AFF0[];

extern void func_00449A28(void *, void (*)(), Moby *);
extern void func_L01_00412298();
extern s32 func_L00_006D1E70(Player *);
extern void func_L01_0053C428(s32, Moby *, u32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);

void func_L01_004146B0(Moby *m, Player *p)
{
    Sub *s = m->xAC;

    if (p->x266D != 0) {
        m->x31 = 0;
        m->x34 |= 1;
    }
    if (p->x266D != 0 && D_0038EB24[0] == 0) {
        func_00449A28(&D_00222BA4, func_L01_00412298, m);
        if (*D_0021DE2C == 1) {
            D_0024AFF0[0] = *D_0021DE2C;
        }
    }
    if (p->x2660 == 0 && p->x1A20 >= 1.0f) {
        s->x2C = 1;
        s->x30 = p->x19FC;
    } else {
        s->x2C = 0;
        s->x30 = 0;
    }
    if (p->x2E10 == 0 && s->x2C != 0) {
        s->x2E++;
        if (s->x2E >= 0x1A) {
            s->x2E = 0;
        }
        if (s->x4 <= 0.0f && func_L00_006D1E70(p) != 0 && s->x2E >= 5 && p->x266D != 0) {
            func_L01_0053C428(p->vt->x4C(p), m, 0x200000FF, 0, 3, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    } else if (p->x266D != 0) {
        func_L01_0053C428(p->vt->x4C(p), m, 0xA0FFFFFF, 0, 3, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
    }
}

