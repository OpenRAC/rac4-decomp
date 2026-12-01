#include "common.h"

typedef struct Vars {
    u8 pad0[4];
    f32 x4;
    u8 pad8[4];
    s16 xC;
    u8 xE;
    u8 xF;
} Vars;

extern s32 D_0021DE3C;
extern s32 D_0021EAD8;
extern s32 D_00222998;
extern void func_L05_003E29B0(u8 *);
extern void func_L05_003E2AD0(u8 *);
extern void func_L05_003E2B10(void *);
extern void func_L05_003E2E80(void);
extern void func_004E2A48(s32);
extern s16 func_004E2EF0(s32, s32, u8 *);
extern s32 func_L00_005A1078(void);
extern void func_00474368(u8 *, s32, s32);
extern void func_00449A28(void *, void (*)(void *), void *);

void func_L05_003E26F8(u8 *arg0) {
    Vars *v;
    s32 ok;

    if (arg0[0x20] == 0) {
        func_L05_003E29B0(arg0);
    }
    v = *(Vars **)(arg0 + 0xAC);
    switch (arg0[0x20]) {
    case 1:
        if (v->xC != -1) {
            func_004E2A48(v->xC);
            v->xC = -1;
        }
        if (v->xE == 0) {
            func_00474368(arg0, 2, -1);
        }
        break;
    case 2:
        if (func_L05_003E2E80 != 0 && v->xC == -1) {
            if (D_0021DE3C == 1 || func_L00_005A1078() != 0) {
                v->xC = func_004E2EF0(0, 0x114, arg0);
            } else {
                v->xC = func_004E2EF0(0, 4, arg0);
            }
        }
        ok = 1;
        if (func_L00_005A1078() == 0) {
            if (v->xF == 0) {
                if (D_0021EAD8 == 0) {
                    ok = 0;
                }
            } else if (v->xF == 1) {
                if (D_0021EAD8 == 3) {
                    ok = 0;
                }
            }
        }
        if (ok) {
            if (v->xE == 1) {
                func_00474368(arg0, 4, -1);
            } else {
                v->x4 += 0.036000002f;
                if (1.0f <= v->x4) {
                    v->x4 = 1.0f;
                    func_00474368(arg0, 3, -1);
                }
                func_L05_003E2AD0(arg0);
            }
        }
        break;
    case 3:
        if (v->xC != -1) {
            func_004E2A48(v->xC);
            v->xC = -1;
        }
        if (v->xE == 1) {
            func_00474368(arg0, 4, -1);
        }
        break;
    case 4:
        if (func_L05_003E2E80 != 0 && v->xC == -1) {
            if (D_0021DE3C == 1 || func_L00_005A1078() != 0) {
                v->xC = func_004E2EF0(0, 0x114, arg0);
            } else {
                v->xC = func_004E2EF0(0, 4, arg0);
            }
        }
        if (v->xE == 0) {
            func_00474368(arg0, 2, -1);
        } else {
            v->x4 -= 0.036000002f;
            if (v->x4 <= 0.0f) {
                v->x4 = 0.0f;
                func_00474368(arg0, 1, -1);
            }
            func_L05_003E2AD0(arg0);
        }
        break;
    }
    func_00449A28(&D_00222998, func_L05_003E2B10, arg0);
}
