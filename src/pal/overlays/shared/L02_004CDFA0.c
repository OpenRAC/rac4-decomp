#include "common.h"

typedef struct Vars {
    s32 x0;
    f32 x4;
    u8 pad8[4];
    s16 xC;
    u8 padE[0x1C - 0xE];
    s32 x1C;
    s32 x20;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[2];
    u8 x23;
    u8 pad24[0x31 - 0x24];
    u8 x31;
    u8 pad32[2];
    u16 x34;
    u8 pad36[0x70 - 0x36];
    f32 x70;
    u8 pad74[0xAC - 0x74];
    Vars *xAC;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

extern s32 D_0021DFEC;
extern s32 D_0022261C;
extern u8 *D_00222894;

extern void func_L02_004CE530(Moby *);
extern void func_L02_004CE5F8(Moby *);
extern s32 func_L02_004CE680(Moby *);
extern void *func_L00_005DE138(void);
extern void func_L02_004CDEF8(void *, s32);
extern void func_L00_00621640(Moby *, s32, s32);
extern void func_L02_004CDF58(void *, Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_00449A28(void *, void (*)(), void *);
extern void func_L02_004CF0F8();
extern s32 func_L02_004CF080(s32);
extern void func_0046C6B0(Moby *);
extern s32 func_004E28D8(Moby *, s16);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_004E2A48(s32);

static inline s32 first(Moby *m)
{
    if ((m->xBE ^ 1) & 1) {
        m->xBE |= 1;
        return 1;
    }
    return 0;
}

void func_L02_004CDFA0(Moby *m)
{
    Vars *v;
    void *ctl;
    void *ctl2;
    Moby *o;
    Moby *o2;
    Moby *o3;

    if (m->x20 == 0) {
        func_L02_004CE530(m);
        return;
    }
    v = m->xAC;
    switch (m->x20) {
    case 2:
        if (first(m)) {
            m->x31 = 1;
            m->x23 = 0x40;
            m->x34 &= 0xFFFE;
        }
        func_L02_004CE5F8(m);
        if (D_0021DFEC == 0 && func_L02_004CE680(m) != 0) {
            ctl = func_L00_005DE138();
            if (v->xC != 0) {
                func_L02_004CDEF8(ctl, v->xC);
            }
            func_L00_00621640(m, 0x11, -1);
            func_L02_004CDF58(ctl, m);
            m->x23 = 0x80;
            v->x4 = 1.0f;
            func_00474368(m, 6, -1);
            func_00449A28(&D_0022261C, func_L02_004CF0F8, m);
            if (v->x0 == -1) {
                break;
            }
            o = (Moby *)(D_00222894 + (v->x0 << 8));
            if (o == 0 || o->x20 == 0xFE || o->x20 == 0xFD || o->x20 == 5 || o->x20 == 6 ||
                o->x20 == 7 || o->x20 == 8) {
                break;
            }
            func_L02_004CDF58(ctl, o);
            func_00474368(o, 7, -1);
            break;
        }
    case 1:
        if (func_L02_004CF080(v->x0) == 0) {
            break;
        }
        func_00474368(m, 3, -1);
        if (v->x1C == -1) {
            break;
        }
        o2 = (Moby *)(D_00222894 + (v->x1C << 8));
        if (o2 == 0 || o2->x20 == 0xFE || o2->x20 == 0xFD) {
            break;
        }
        func_00474368(o2, 2, -1);
        break;
    case 3:
        if (first(m)) {
            m->x31 = 1;
            m->x34 &= 0xFFFE;
        }
        func_L02_004CE5F8(m);
        v->x4 += 0.060000002f;
        if (1.0f <= v->x4) {
            v->x4 = 1.0f;
            func_00474368(m, 4, -1);
        }
        m->x23 = v->x4 * 200.0f;
        if (func_L02_004CE680(m) != 0) {
            ctl2 = func_L00_005DE138();
            if (v->xC != 0) {
                func_L02_004CDEF8(ctl2, v->xC);
            }
            func_L02_004CDF58(ctl2, m);
            func_00474368(m, 5, -1);
        }
        func_L00_00621640(m, 0x11, -1);
        func_00449A28(&D_0022261C, func_L02_004CF0F8, m);
        break;
    case 4:
        func_L02_004CE5F8(m);
        if (func_L02_004CE680(m) != 0) {
            ctl2 = func_L00_005DE138();
            if (v->xC != 0) {
                func_L02_004CDEF8(ctl2, v->xC);
            }
            func_L02_004CDF58(ctl2, m);
            func_00474368(m, 5, -1);
        }
        func_L00_00621640(m, 0x11, -1);
        func_00449A28(&D_0022261C, func_L02_004CF0F8, m);
        break;
    case 5:
    case 6:
        func_L02_004CE5F8(m);
        v->x4 -= 0.060000002f;
        if (v->x4 <= 0.0f) {
            v->x4 = 0.0f;
            func_00474368(m, 8, -1);
        }
        m->x70 *= 1.1f;
        if (m->x20 == 6) {
            m->x23 = v->x4 * 128.0f;
        } else {
            m->x23 = v->x4 * 255.0f;
        }
        func_00449A28(&D_0022261C, func_L02_004CF0F8, m);
        break;
    case 7:
        func_L02_004CE5F8(m);
        if (first(m)) {
            m->x23 = 0x80;
            v->x4 = 1.0f;
        }
        v->x4 -= 0.060000002f;
        if (v->x4 <= 0.0f) {
            v->x4 = 0.0f;
            func_00474368(m, 8, -1);
        }
        m->x70 *= 0.9f;
        m->x23 = v->x4 * 128.0f;
        func_00449A28(&D_0022261C, func_L02_004CF0F8, m);
        break;
    case 8:
        if (v->x1C != -1) {
            o3 = (Moby *)(D_00222894 + (v->x1C << 8));
            if (o3 != 0 && o3->x20 != 0xFE && o3->x20 != 0xFD && o3->xAC != 0) {
                o3->xAC->x0 = -1;
            }
        }
        func_0046C6B0(m);
        return;
    }
    if ((u8)(m->x20 - 3) < 2) {
        if (v->x20 != -1) {
            if (func_004E28D8(m, v->x20) == 0) {
                v->x20 = -1;
            }
            if (v->x20 != -1) {
                return;
            }
        }
        v->x20 = func_004E2EF0(0, 4, m);
    } else if (v->x20 != -1) {
        func_004E2A48(v->x20);
        v->x20 = -1;
    }
}
