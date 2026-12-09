/* cflags: -ffast-math */
#include "common.h"

#include "vu0.h"

extern void *func_005A16E8(void *);
extern s32 func_L01_00572A68(s32 arg0, void *arg1);
extern s32 func_L01_00573B80(void *o, f32 x, f32 y, f32 z);
extern s32 D_24B080[];

// If the object at arg1 has a target (func_005A16E8 non-null), moves D_24B080 toward it and passes it on to func_L01_00572A68 with the owner's +0x3F8 field.
void func_L01_0056AA58(void *arg0, void *arg1)
{
    u8 *target;
    f32 z;
    vu0_q v;

    target = func_005A16E8(arg1);
    if (target != 0) {
        z = *(f32 *)(target + 0x34);
        v = *(vu0_q *)((u8 *)arg1 + 0x10);
        func_L01_00573B80(D_24B080, vec_x(v), vec_y(v), z < 8.0f ? z : 8.0f);
        func_L01_00572A68(*(s32 *)((u8 *)arg0 + 0x3F8), D_24B080);
    }
}
