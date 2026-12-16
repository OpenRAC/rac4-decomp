#include "common.h"
#include "vu0.h"

extern vu0_q func_0047ADF0(vu0_q, vu0_q, f32);
extern s32 func_00441088(vu0_q *, void *, s32, s32, s32);

s32 func_L01_003D43C0(u8 *arg0, u8 *arg1) {
    vu0_q q = func_0047ADF0(*(vu0_q *)(arg0 + 0x10), *(vu0_q *)(arg0 + 0x10), -0.5f);
    return func_00441088(&q, arg1 + 0xF0, 0x1002, 0, 0) == 0;
}
