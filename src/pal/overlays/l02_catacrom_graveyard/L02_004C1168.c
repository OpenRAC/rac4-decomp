#include "common.h"

typedef struct Vars {
    u8 pad0[0x60];
    s32 x60;
    s32 x64;
    s32 x68;
    s32 x6C;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x10];
    u8 x31;
    u8 pad32[2];
    u16 x34;
    u8 pad36[0x62];
    s32 x98;
    u8 pad9C[0x10];
    Vars *xAC;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

typedef struct Hook {
    u8 pad0[4];
    s32 (*x4)(void *);
} Hook;

extern s32 func_L02_004C1490(Moby *);
extern void func_L02_004C1538(Moby *);
extern Hook *func_0046DD08(s32, s32, s32);
extern void func_0046C6B0(void *);
extern s32 func_00453CE8(s32 *);
extern void func_00474368(void *, s32, s32);
extern void func_L01_005264B8(s32);
extern s32 func_L01_00526708(s32);
extern s32 func_L01_005A4DB0(Moby *, s32, s32);
extern s16 *D_00288C60[];
extern u8 *D_00222894;
s32 D_002228E0 = 0;

static inline s32 first(Moby *m)
{
    if ((m->xBE ^ 1) & 1) {
        m->xBE |= 1;
        return 1;
    }
    return 0;
}

void func_L02_004C1168(Moby *m)
{
    Vars *pv = m->xAC;
    s16 *p;
    s16 *q;
    u8 *o;
    Hook *h;
    s32 ok;

    if (func_L02_004C1490(m) != 0) {
        return;
    }
    switch (m->x20) {
    case 1:
        if (pv->x60 == -1) {
            return;
        }
        ok = 1;
        for (p = D_00288C60[pv->x60];
             (pv->x60 & 0xFF) != 0xFF && pv->x60 <= D_002228E0 && p != 0 &&
             (p[-1] >= 0 || p == D_00288C60[pv->x60]);
             p++) {
            o = D_00222894 + ((*p & 0x7FFF) << 8);
            if (o == 0) {
                break;
            }
            h = func_0046DD08(0x26EB, 0x14, 8);
            if (h != 0 && h->x4 != 0) {
                if (h->x4(o) == 0) {
                    ok = 0;
                }
            }
        }
        if (ok == 0) {
            return;
        }
        func_00474368(m, 2, -1);
        return;
    case 2:
        if (first(m)) {
            pv->x6C = (f32)pv->x64 * 50.0f;
            if (pv->x68 != -1) {
                func_L01_005264B8(pv->x68);
            }
        }
        if (func_00453CE8(&pv->x6C) == 0) {
            return;
        }
        func_00474368(m, 3, -1);
        return;
    case 3:
        if (first(m)) {
            for (q = D_00288C60[pv->x60];
                 (pv->x60 & 0xFF) != 0xFF && pv->x60 <= D_002228E0 && q != 0 &&
                 (q[-1] >= 0 || q == D_00288C60[pv->x60]);
                 q++) {
                u8 *t = D_00222894 + ((*q & 0x7FFF) << 8);

                if (t == 0) {
                    break;
                }
                func_0046C6B0(t);
            }
            func_L02_004C1538(m);
            func_L01_005A4DB0(m, 0x274B, 0);
            m->x31 = 0;
            m->x34 |= 1;
        }
        if (pv->x68 == -1 || func_L01_00526708(pv->x68) != 0) {
            h = func_0046DD08(0x20ED, 0x12, 8);
            if (h != 0) {
                ((void (*)(void))h->x4)();
            }
            m->x31 = 0;
            m->x98 = 0;
            m->x34 |= 3;
            func_00474368(m, 4, -1);
        }
        return;
    }
}
