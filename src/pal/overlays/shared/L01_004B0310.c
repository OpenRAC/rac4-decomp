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

extern s32 D_0021DE3C;
extern s32 D_0021DFEC;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern Moby *D_003660F8[10];

extern s32 func_L01_0058A000(void *);
extern s32 func_L01_004B0620(s32);
extern void func_L00_00714A40(void *);
extern s32 func_00453CE8(s32 *);
extern void func_004E2EF0(s32 a, s32 b, Moby *m);
extern s32 func_L01_00589E70(Moby *m);
extern void func_00474368(Moby *m, s32 a, s32 b);
extern s32 func_0045E850(s32 id);
extern void func_L01_005DBFC8(s32 a, s32 b, s32 c, s32 d);
extern void func_L01_005DBFA0(s32 a, s32 b, s32 c);
extern void func_005283E0(Moby *);
extern void func_00528508(Moby *);

void func_L01_004B0310(Moby *m) {
    Vars *v;
    s32 first;
    s32 i;
    s32 j;
    s32 k;
    s32 pct;
    Moby *p;
    Moby *last;

    if (D_0021DE3C == 2) {
        return;
    }
    if (func_L01_0058A000(m) != 0) {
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
        v->xA0 = func_L01_004B0620(v->x6C);
        if (v->x74[0] == 0) {
            for (j = 0; j < 5; j++) {
                v->x74[j] = v->x70;
            }
        }
        v->xAC = (f32)v->x74[D_0021DFEC] * 50.0f;
        func_L00_00714A40(m);
        if (v->x8C[0] == 0) {
            for (k = 0; k < 5; k++) {
                v->x8C[k] = v->x88;
            }
        }
        v->xB0 = 1;
        m->x31 = 0;
        m->x34 |= 1;
        } else {
            func_00474368(m, 1, -1);
        }
        break;
    case 1:
        if (func_00453CE8(&v->xAC) != 0) {
            func_004E2EF0(1, 0x130, m);
        } else if ((v->xAC < 501 && v->xAC % 50 == 0) || v->xAC % 3000 == 0) {
            func_004E2EF0(0, 0x130, m);
        }
        pct = (f32)v->xA0 * (f32)v->x8C[D_0021DFEC] / 100.0f + 0.5f;
        func_L01_005DBFA0(0, func_0045E850(0x255D), v->xAC);
        func_L01_005DBFC8(0, func_0045E850(0x255C), v->xA8, pct);
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
            func_L01_005DBFA0(1, func_0045E850(0x255D), v->xAC);
            func_L01_005DBFC8(1, func_0045E850(0x255C), v->xA8, pct);
        }
        if (func_L01_00589E70(m) != 0) {
            last = NULL;
            for (i = 0, p = D_003660F8[0]; i < 10; p = D_003660F8[++i]) {
                if (p != NULL) {
                    func_005283E0(p);
                    last = p;
                }
            }
            if (last != NULL) {
                func_00528508(last);
            }
            func_00474368(m, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
