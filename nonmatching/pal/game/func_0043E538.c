/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 87/540 (35 words differ).
 * First differing words at +0xCC, +0xE4, +0xF0, +0xF4.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_0043E538 nonmatching/pal/game/func_0043E538.c --diff
 */
#include "vu0.h"

extern s32 func_0046CD28(u8 *, u8 *, s32, s32);
extern void func_0046CB00(u8 *, s32, vu0_q *);
extern vu0_q func_0047B378(u8 *, vu0_q, s32);

void func_0043E538(u8 *arg0, s32 arg1, s32 arg2, u8 *arg3, u8 *arg4, s32 arg5, s32 arg6, s32 arg7, f32 f0) {
    vu0_q scratch, vec;
    u8 *ptr3;
    *(s32 *)(arg0 + 0x98) = 0;
    ptr3 = *(u8 **)(arg0 + 0xAC);
    *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) | 0x100);
    *(vu0_q *)(ptr3) = *(vu0_q *)(arg3);
    *(vu0_q *)(ptr3 + 0x10) = *(vu0_q *)(arg4);
    *(f32 *)(ptr3 + 0x38) = 0.449999988f;
    *(f32 *)(ptr3 + 0x3C) = 0.0400000028f;
    *(f32 *)(ptr3 + 0x40) = 0.5f;
    *(f32 *)(ptr3 + 0x44) = 0.0157079641f;
    *(f32 *)(ptr3 + 0x48) = (f0 * 0.000400000019f);
    *(f32 *)(ptr3 + 0x4C) = 0.00251327432f;
    *(u16 *)(ptr3 + 0x34) = arg6;
    *(u8 *)(ptr3 + 0x5E) = arg5;
    *(s32 *)(ptr3 + 0x60) = arg7;
    *(u8 *)(ptr3 + 0x5D) = arg1;
    *(u8 *)(ptr3 + 0x58) = 0;
    *(u8 *)(ptr3 + 0x5C) = 0;
    *(s32 *)(ptr3 + 0x30) = 0;
    switch (arg1) {
    case 0:
        vec = vu0_scale_f(*(vu0_q *)arg0, 0.0009765625f);
        *(vu0_q *)(ptr3 + 0x20) = vec;
        vec = vu0_set_w(vec, vu0_upper((u64)vu0_bits(*(f32 *)(arg0 + 0xC) * 0.0009765625f) << 32));
        *(vu0_q *)(ptr3 + 0x20) = vec;
        vec = vu0_sub_xyz(vec, *(vu0_q *)(arg0 + 0x10));
        *(vu0_q *)(ptr3 + 0x20) = vec;
        *(vu0_q *)(ptr3 + 0x20) = func_0047B378(arg0, vec, 0);
        break;
    case 2:
        *(u16 *)(ptr3 + 0x36) = arg2;
        *(u16 *)(arg0 + 0x74) = (1 << arg2) | 0x8000;
        ptr3[0x58] = func_0046CD28(arg0, ptr3 + 0x20, *(s32 *)(ptr3 + 0x30), arg2);
        vec = *(vu0_q *)(ptr3 + 0x20);
        vec = vu0_sub_xyz(vec, *(vu0_q *)(arg0 + 0x10));
        *(vu0_q *)(ptr3 + 0x20) = vec;
        *(vu0_q *)(ptr3 + 0x20) = func_0047B378(arg0, vec, 0);
        break;
    case 3:
        vec = vu0_scale_f(*(vu0_q *)arg0, 0.0009765625f);
        *(vu0_q *)(ptr3 + 0x20) = vec;
        vec = vu0_set_w(vec, vu0_upper((u64)vu0_bits(*(f32 *)(arg0 + 0xC) * 0.0009765625f) << 32));
        *(vu0_q *)(ptr3 + 0x20) = vec;
        vec = vu0_sub_xyz(vec, *(vu0_q *)(arg0 + 0x10));
        *(vu0_q *)(ptr3 + 0x20) = vec;
        *(vu0_q *)(ptr3 + 0x20) = func_0047B378(arg0, vec, 0);
        break;
    case 1:
        *(u16 *)(ptr3 + 0x36) = arg2;
        *(u16 *)(arg0 + 0x74) = (1 << arg2) | 0x8000;
        func_0046CB00(arg0, arg2, &scratch);
        vec = scratch;
        vec = vu0_sub_xyz(vec, *(vu0_q *)(arg0 + 0x10));
        *(vu0_q *)(ptr3 + 0x20) = vec;
        *(vu0_q *)(ptr3 + 0x20) = func_0047B378(arg0, vec, 0);
        break;
    }
}
