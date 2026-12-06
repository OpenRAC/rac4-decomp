#include "common.h"
#include "vu0.h"

extern s32 func_01E9E270(u8, void *, s32, s32, s32, s32);
extern u8 D_00172160[];
extern s32 D_00212134[];

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
} Type1;

/* Build a local packet with unpacked position and call func_01E9E270 when D_00172160+0x258 is zero. */
void func_L00_006EA9C8(u8 *arg0, vu0_q *arg1, s32 arg2, s8 arg3, s32 arg4) {
    Type1 local;
    u8 *p;
    vu0_q v;

    local.fD = arg0[0x2F10];
    local.fC = arg0[0x31CD];
    local.fE = arg0[0x31CE];
    if (arg2 != 0) {
        local.fE |= 0x40;
    }
    if (arg4 != 0) {
        local.fE |= 0x20;
    }
    local.fD |= (arg3 + 1) << 4;
    p = D_00172160;
    v = *arg1;
    local.f0 = vec_x(v);
    local.f4 = vec_y(v);
    local.f8 = vec_z(v);
    if (*(s32 *)(p + 0x258) == 0) {
        func_01E9E270(p[0x7F8], *(void **)(p + 8), -1, D_00212134[0], 0x10, (s32)&local);
    }
}
