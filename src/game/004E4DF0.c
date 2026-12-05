/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/frontbin/3A87D8.c (func_003A88B8). */
extern s32 func_004E2AF8(s32);
extern s32 D_00221E04;
extern u8 D_00171C08[];
extern s32 D_0023A800[];
extern u8 D_00171DF5[];
extern u8 D_001C2040[];
extern void func_0045C8E8(s32 *);
extern void func_004E4EB8(s32, s32, s32, s32, s32);
void func_004E4DF0(s32 arg) {
    u32 *p;
    s32 idx;
    s32 v;
    s32 d;
    s32 x;
    s32 arr;
    u8 *q;
    s32 f;
    if (arg < 0) {
        D_00221E04 = 0;
        return;
    }
    idx = func_004E2AF8(arg);
    p = (u32 *)(D_00171C08 + (((u32)arg >> 5) << 2));
    *p |= 1 << (arg & 0x1F);
    func_0045C8E8(D_0023A800);
    q = D_001C2040;
    arr = (s32)q + 8;
    x = (idx * 4 + 2) << 2;
    v = *(s32 *)(x + arr);
    d = D_00171DF5[0];
    if (D_0023A800[0]) d = 0;
    f = idx == 0x18;
    func_004E4EB8(v + *(s32 *)(q + 4), *(s32 *)(D_001C2040 + x + 0xC), (idx << 4) + arr, d, f);
}
