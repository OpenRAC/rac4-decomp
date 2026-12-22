#include "common.h"

typedef struct Vars {
    u8 pad0[0x6C];
    s32 x6C;
    s32 x70;
    s32 x74[5];
    s32 x88;
    s32 x8C[5];
    s32 xA0;
    u8 padA4[4];
    s32 xA8;
    s32 xAC;
    s32 xB0;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xF];
    u8 x30;
    u8 x31;
    u8 pad32[2];
    u16 x34;
    u8 pad36[0x76];
    Vars *xAC;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

extern s32 D_0021DDB4;
extern s32 D_0021DF64;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern Moby *D_003660F8[10];

extern s32 func_L01_00585D40(void *);
extern s32 func_L01_004AEB30(s32);
extern void func_L00_00710C10(void *);
extern s32 func_004534D0(s32 *);
extern void func_004E1F90(s32 a, s32 b, Moby *m);
extern s32 func_L01_00585BB0(Moby *m);
extern void func_00473A88(Moby *m, s32 a, s32 b);
extern s32 func_0045E038(s32 id);
extern void func_L01_005D7518(s32 a, s32 b, s32 c, s32 d);
extern void func_L01_005D74F0(s32 a, s32 b, s32 c);
extern void func_005271E8(Moby *);
extern void func_00527310(Moby *);

void func_L01_004AE820(Moby *m) {
    Vars *v;
    s32 first;
    s32 i;
    s32 j;
    s32 k;
    s32 pct;
    Moby *p;
    Moby *last;

    if (D_0021DDB4 == 2) {
        return;
    }
    if (func_L01_00585D40(m) != 0) {
        return;
    }
    v = m->xAC;
    switch (m->x20) {
    case 0:
        if ((m->xBE ^ 1) & 1) {
            m->xBE |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first != 0) {
        m->x30 = 0xFF;
        v->xA0 = func_L01_004AEB30(v->x6C);
        if (v->x74[0] == 0) {
            for (j = 0; j < 5; j++) {
                v->x74[j] = v->x70;
            }
        }
        v->xAC = (f32)v->x74[D_0021DF64] * 6e+01f;
        func_L00_00710C10(m);
        if (v->x8C[0] == 0) {
            for (k = 0; k < 5; k++) {
                v->x8C[k] = v->x88;
            }
        }
        v->xB0 = 1;
        m->x31 = 0;
        m->x34 |= 1;
        } else {
            func_00473A88(m, 1, -1);
        }
        break;
    case 1:
        if (func_004534D0(&v->xAC) != 0) {
            func_004E1F90(1, 0x130, m);
        } else if ((v->xAC < 601 && v->xAC % 60 == 0) || v->xAC % 3600 == 0) {
            func_004E1F90(0, 0x130, m);
        }
        pct = (f32)v->xA0 * (f32)v->x8C[D_0021DF64] / 100.0f + 0.5f;
        func_L01_005D74F0(0, func_0045E038(0x255D), v->xAC);
        func_L01_005D7518(0, func_0045E038(0x255C), v->xA8, pct);
        if (D_0021E824 == 0 && D_0021E828 == 1) {
            func_L01_005D74F0(1, func_0045E038(0x255D), v->xAC);
            func_L01_005D7518(1, func_0045E038(0x255C), v->xA8, pct);
        }
        if (func_L01_00585BB0(m) != 0) {
            last = NULL;
            for (i = 0, p = D_003660F8[0]; i < 10; p = D_003660F8[++i]) {
                if (p != NULL) {
                    func_005271E8(p);
                    last = p;
                }
            }
            if (last != NULL) {
                func_00527310(last);
            }
            func_00473A88(m, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
