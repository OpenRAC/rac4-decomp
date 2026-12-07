#include "common.h"
#include "vu0.h"

extern void *func_00595D00(void);
extern f32 func_L00_005BCEC8(f32, f32);
extern s32 func_L01_005AC260(void *, void *, f32, f32);
extern void *D_297680[];

/* Look up table entry by arg1 and dispatch func_L01_005AC260 with the planar angle. */
s32 func_L01_005AB670(u8 *arg0, s32 arg1, f32 arg2) {
    s32 result;

    if (arg1 != -1) {
        u8 *entry = D_297680[arg1];
        u8 *rec = func_00595D00();
        vu0_q v0 = *(vu0_q *)(arg0 + 0x10);
        vu0_q v1 = *(vu0_q *)((rec[0x10A] << 4) + (u32)entry + 0x10);
        result = func_L01_005AC260(arg0, entry, arg2, func_L00_005BCEC8(vec_x(v1) - vec_x(v0), vec_y(v1) - vec_y(v0)));
    } else {
        result = 0;
    }
    return result;
}
