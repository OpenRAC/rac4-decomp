#include "common.h"
#include "vu0.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern void func_L01_00591BD8(u8 *, s32, s32);

struct Type1;

typedef struct {
    u8 pad0[0x9C];
    struct Type1 *f9C;
    f32 fA0;
} Type2;

typedef struct Type1 {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Type2 *fAC;
} Type1;

/* Set target at +0x9C, store yaw angle to +0xA0, and switch to state 5 when +0x20 is 1. */
s32 func_L01_00481790(Type1 *arg0, Type1 *arg1) {
    Type2 *p = arg0->fAC;
    vu0_q v0;
    vu0_q v1;

    if (arg0->f20 == 1) {
        p->f9C = arg1;
        v0 = arg1->f10;
        v1 = arg0->f10;
        p->fA0 = func_L00_005BCEC8(vec_x(v0) - vec_x(v1), vec_y(v0) - vec_y(v1));
        func_L01_00591BD8((u8 *)arg0, 5, -1);
        return 1;
    }
    return p->f9C == arg1;
}
