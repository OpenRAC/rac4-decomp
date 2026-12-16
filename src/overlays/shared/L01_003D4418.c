#include "common.h"
#include "vu0.h"

extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);
extern void func_L00_005F1778(void *, void *, s32);
extern s32 func_00441088(void *, void *, s32, void *, s32);

s32 func_L01_003D4418(u8 *arg0, u8 *arg1) {
    vu0_q local0;
    vu0_q res;

    res = func_0047ADF0(*(vu0_q *)(arg0 + 0x10), *(vu0_q *)(arg0 + 0x10), -0.5f);
    func_L00_005F1778(*(void **)(arg1 + 0x2B0), &local0, 0);
    return func_00441088(&res, &local0, 0x1002, *(void **)(arg1 + 0x2B0), 0) == 0;
}
