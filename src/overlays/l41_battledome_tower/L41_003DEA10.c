#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Other Other;

typedef struct OtherVt {
    u8 pad0[0x4C];
    s32 (*x4C)(Other *);
} OtherVt;

struct Other {
    u8 pad0[0x14];
    OtherVt *x14;
    u8 pad18[0xA0 - 0x18];
    u128 xA0;
    u8 padB0[0x266D - 0xB0];
    u8 x266D;
    u8 pad266E[0x2F10 - 0x266E];
    s32 x2F10;
};

typedef struct Vars {
    u8 pad0[0x70];
    s32 x70[10];
    s32 x98[10];
} Vars;

extern f32 D_002224E0;
extern s32 D_0021DDB8;
extern u8 *D_00222794;

extern void func_L01_003DA310(u128, f32);
extern void func_L01_003DA480(u128, f32);
extern void func_L01_003DA5D8(u128, f32);
extern s32 func_004534D0(s32 *);
extern s32 func_L41_003DF570(u8 *, s32);
extern void func_L41_003DF528(u8 *, s32);

void func_L41_003DEA10(u8 *moby, Other *other) {
    Vars *vars;
    s32 idx;
    s32 slot;
    s32 neg;
    s32 i;
    s32 k;
    u8 *p;

    idx = other->x2F10;
    vars = *(Vars **)(moby + 0xAC);
    slot = -1;
    if (other->x266D != 0) {
        slot = other->x14->x4C(other);
    }
    if (slot != -1) {
        f32 *t = &(&D_002224E0)[slot];
        if (*t > 0.0f) {
            *t -= 0.05f;
            if (*t < 0.0f) {
                *t = 0.0f;
            }
        }
    }
    if (vars->x70[idx] == 0) {
        return;
    }
    neg = 0;
    moby[0x30] = 0xFF;
    if (vars->x70[idx] < 0) {
        neg = 1;
        vars->x70[idx] = -vars->x70[idx];
    }
    if (D_0021DDB8 % 10 == 0) {
        if (neg) {
            for (k = 99; k >= 0; k--) {
                func_L01_003DA310(other->xA0, 1.0f);
            }
        } else {
            for (k = 99; k >= 0; k--) {
                func_L01_003DA480(other->xA0, 1.0f);
            }
        }
    }
    for (i = 0; i < ((60 - vars->x70[idx]) / 8) * 0.5f; i++) {
        func_L01_003DA5D8(other->xA0, 1.0f - (60.0f - vars->x70[idx]) / 60.0f * 0.75f);
    }
    if (func_004534D0(&vars->x70[idx]) != 0) {
        if (slot != -1 && !neg) {
            f32 *t = &(&D_002224E0)[slot];
            *t = 0.6f;
        }
        if (!neg && other->x266D != 0 && vars->x98[idx] != -1) {
            p = D_00222794 + (vars->x98[idx] << 8);
            if (p != NULL && func_L41_003DF570(p, idx) == 0) {
                func_L41_003DF528(p, idx);
            }
        }
        vars->x98[idx] = -1;
    }
    if (neg && vars->x70[idx] == 0x37 && slot != -1) {
        (&D_002224E0)[slot] = 0.6f;
    }
    if (neg) {
        vars->x70[idx] = -vars->x70[idx];
    }
}
