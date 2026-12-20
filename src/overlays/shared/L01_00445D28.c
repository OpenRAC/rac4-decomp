#include "common.h"

typedef struct {
    u8 pad0[0x24];
    struct {
        u8 pad0[0x10];
        s32 f10;
    } *f24;
    u8 pad28[0x70];
    s32 f98;
} Moby445D28;

typedef struct {
    u8 pad0[8];
    Moby445D28 *f8;
    f32 fC;
    u8 pad10[4];
    s16 f14;
    u8 f16;
    u8 pad17;
    s32 f18;
    s32 f1C;
} Vars445D28;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Vars445D28 *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
} Parent445D28;

extern s32 D_00222A98;
extern void func_L01_004463A8(void);
extern s32 D_0021DDB4;
extern u8 D_00230280[];

extern void func_L01_00446060(Parent445D28 *);
extern void func_00473A88(Parent445D28 *, s32, s32);
extern s32 func_004534D0(s32 *);
extern void func_004493E8(void *, void (*)(void), Parent445D28 *);
extern s32 func_004E1978(Parent445D28 *, s16);
extern s16 func_004E2118(s32, s32, Parent445D28 *, void *, s32);
extern s16 func_004E1F90(s32, s32, Parent445D28 *);
extern void func_004E1AE8(s16);

static __inline__ s32 enter_state(Parent445D28 *p) {
    s32 r = (p->fBE ^ 1) & 1;
    if (r != 0) {
        p->fBE |= 1;
        return 1;
    }
    return 0;
}

void func_L01_00445D28(Parent445D28 *arg0) {
    Vars445D28 *s0;

    if (arg0->f20 == 0) {
        func_L01_00446060(arg0);
    }

    s0 = arg0->fAC;
    switch (arg0->f20) {
    case 1:
        if (enter_state(arg0)) {
            s0->fC = 1.0f;
            s0->f8->f98 = s0->f8->f24->f10;
        }
        if (s0->f16 == 1) {
            s0->f8->f98 = 0;
            func_00473A88(arg0, 2, -1);
        }
        break;
    case 2:
        if (enter_state(arg0)) {
            s0->f1C = s0->f18;
        }
        if (func_004534D0(&s0->f1C) != 0) {
            if (s0->f16 == 0) {
                func_00473A88(arg0, 4, -1);
            } else {
                s0->fC -= 0.05f;
                if (s0->fC <= 0.0f) {
                    s0->fC = 0.0f;
                    func_00473A88(arg0, 3, -1);
                }
            }
        }
        break;
    case 3:
        if (enter_state(arg0)) {
            s0->fC = 0.0f;
        }
        if (s0->f16 == 0) {
            func_00473A88(arg0, 4, -1);
        }
        break;
    case 4:
        if (enter_state(arg0)) {
            s0->f1C = s0->f18;
        }
        if (func_004534D0(&s0->f1C) != 0) {
            if (s0->f16 == 1) {
                func_00473A88(arg0, 2, -1);
            } else {
                s0->fC += 0.05f;
                if (s0->fC >= 1.0f) {
                    s0->fC = 1.0f;
                    func_00473A88(arg0, 1, -1);
                }
            }
        }
        break;
    }

    if (s0->fC > 0.0f) {
        func_004493E8(&D_00222A98, func_L01_004463A8, arg0);
        if (s0->f14 != -1) {
            if (func_004E1978(arg0, s0->f14) == 0) {
                s0->f14 = -1;
            }
        }
        if (s0->f14 == -1) {
            if (D_0021DDB4 == 1) {
                s0->f14 = func_004E2118(0, 4, arg0, D_00230280, 0x20DC);
            } else {
                s0->f14 = func_004E1F90(0, 4, arg0);
            }
        }
    } else if (s0->f14 != -1) {
        func_004E1AE8(s0->f14);
        s0->f14 = -1;
    }
}
