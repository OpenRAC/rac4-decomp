#include "common.h"

// Clear flag 1 of the object at pvar+0x4, set its +0x31 and call func_L01_00591BD8(moby, 1, -1).

typedef struct Type3 {
    char _p0[0x31];
    u8 f31;
    char _p32[0x34 - 0x32];
    u16 mode_flags;
} Type3;

typedef struct Type2 {
    char _p0[0x4];
    Type3 *model;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
} Type1;

extern void func_L01_00591BD8(Type1 *arg0, s32 arg1, s32 arg2);

void func_L01_004B01C0(Type1 *moby) {
    Type2 *vars = moby->vars;
    Type3 *model = vars->model;

    if (model != 0) {
        model->mode_flags &= ~1;
        vars->model->f31 = 1;
        func_L01_00591BD8(moby, 1, -1);
    }
}
