#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    struct {
        u8 pad0[0x10];
        s32 f10;
    } *f24;
    u8 pad28[0x70];
    s32 f98;
} Moby4522F8;

typedef struct {
    s32 f0;
    Moby4522F8 *f4;
    u8 pad8[4];
    f32 fC;
    s16 f10;
    u8 f12;
    u8 pad13[5];
    s32 f18;
    s32 f1C;
} Vars4522F8;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Vars4522F8 *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
} Parent4522F8;

typedef struct {
    u8 pad0[0x30];
    vu0_q f30;
    u8 pad40[0x40];
} Elem80_4522F8;

extern s32 D_00222A98;
extern void func_L01_004528E0(void);
extern s32 D_0021DDB4;
extern u8 D_00230280[];
extern Elem80_4522F8 *D_00222DA0;

extern void func_L01_00452698(Parent4522F8 *);
extern void func_00473A88(Parent4522F8 *, s32, s32);
extern s32 func_004534D0(s32 *);
extern void func_004493E8(void *, void (*)(void), Parent4522F8 *);
extern s32 func_004E1978(Parent4522F8 *, s16);
extern s16 func_004E2118(s32, s32, Parent4522F8 *, void *, s32);
extern s16 func_004E1F90(s32, s32, Parent4522F8 *);
extern void func_004E1AE8(s16);

static __inline__ s32 enter_state(Parent4522F8 *p) {
    s32 r = (p->fBE ^ 1) & 1;
    if (r != 0) {
        p->fBE |= 1;
        return 1;
    }
    return 0;
}

void func_L01_004522F8(Parent4522F8 *arg0) {
    Vars4522F8 *s0;

    if (arg0->f20 == 0) {
        func_L01_00452698(arg0);
    }

    s0 = arg0->fAC;
    switch (arg0->f20) {
    case 1:
        if (enter_state(arg0)) {
            s0->f4->f98 = s0->f4->f24->f10;
        }
        if (s0->f10 != -1) {
            if (func_004E1978(arg0, s0->f10) == 0) {
                s0->f10 = -1;
            }
        }
        if (s0->f10 == -1) {
            if (D_0021DDB4 == 1) {
                s0->f10 = func_004E2118(1, 4, arg0, D_00230280, 0x2108);
            } else {
                s0->f10 = func_004E1F90(1, 4, arg0);
            }
        }
        if (s0->f12 == 0) {
            s0->f4->f98 = 0;
            if (s0->f10 != -1) {
                func_004E1AE8(s0->f10);
                s0->f10 = -1;
            }
            func_00473A88(arg0, 2, -1);
        }
        break;
    case 2:
        if (enter_state(arg0)) {
            if (D_0021DDB4 == 1) {
                func_004E2118(2, 0, arg0, D_00230280, 0x2108);
            } else {
                func_004E1F90(2, 0, arg0);
            }
            s0->f1C = s0->f18;
        }
        if (func_004534D0(&s0->f1C) != 0) {
            if (s0->f12 == 1) {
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
        if (s0->f12 == 1) {
            func_00473A88(arg0, 4, -1);
        }
        break;
    case 4:
        if (enter_state(arg0)) {
            if (D_0021DDB4 == 1) {
                func_004E2118(0, 0, arg0, D_00230280, 0x2108);
            } else {
                func_004E1F90(0, 0, arg0);
            }
            s0->f1C = s0->f18;
        }
        if (func_004534D0(&s0->f1C) != 0) {
            if (s0->f12 == 0) {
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
        void (*fn)(void) = func_L01_004528E0;
        s0->f4->f10 = ((Elem80_4522F8 *)((u8 *)D_00222DA0 + (s0->f0 << 7)))->f30;
        func_004493E8(&D_00222A98, fn, arg0);
    }
}
