/* cflags: @divpad */
#include "common.h"

typedef int q128 __attribute__((mode(TI)));

extern u8 *func_L00_00607800(s32);
extern u8 *D_298978[];

// Allocate a kind-8 packet and fill it with two vectors, ids and a per-step rate.
void func_L01_005C12F8(q128 *arg0, q128 *arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    u8 *pkt;
    u8 *q;

    if (arg4 == 0) {
        return;
    }
    pkt = func_L00_00607800(8);
    if (pkt == 0) {
        return;
    }
    *(q128 *)(pkt + 0x10) = *arg0;
    pkt[9] = 0xA4;
    pkt[3] = 0x48;
    *(s32 *)(pkt + 4) = arg2;
    pkt[1] = 0;
    *(s32 *)(pkt + 0xC) = 0;
    pkt[8] = 0;
    pkt[2] = *D_298978[0];
    q = pkt + 0x20;
    *(q128 *)q = *arg1;
    *(s16 *)(pkt + 0xA) = arg4;
    *(f32 *)(q + 0x1C) = arg5 / arg4;
    *(s32 *)(q + 0x10) = arg2;
    *(s32 *)(q + 0x18) = arg4;
    *(s32 *)(q + 0x14) = arg3;
}
