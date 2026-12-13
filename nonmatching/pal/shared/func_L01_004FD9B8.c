/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf4 */
/* PAL SCES_532.85 near miss. BYTES 53/636 (17 words differ).
 * First differing words at +0xF4, +0xF8, +0xFC, +0x100.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004FD9B8 nonmatching/pal/shared/func_L01_004FD9B8.c --diff
 */
#include "vu0.h"

extern u8 *func_0046C1F0(s32, s32);
extern f32 func_004748C0(vu0_q, s32, u8 *, f32, f32);
extern vu0_q D_L01_00242480;
extern void func_00470FD0(u8 *);
extern void func_0046D258(u8 *, s32, u8 *);

void func_L01_004FD9B8(u8 *arg0) {
    u8 scratch[0x50] __attribute__((aligned(16)));
    u8 *ptr1;
    u8 *ptr2;
    u16 value3;
    u8 value4;
    u16 value5;
    f32 scalar6;
    vu0_q vec7;
    vu0_q vec8;
    vu0_q vec9;
    vu0_q vec10;
    vu0_q vec11;
    vu0_q vec12;
    vu0_q vec13, weight;
    vu0_q *up, *right, *front, *basis;

    ptr1 = *(u8 **)(arg0 + 0xAC);
    ptr2 = func_0046C1F0(0x2738, 0);
    if (ptr2 != 0) {
        *(u8 **)(ptr1 + 0x274) = ptr2;
        value3 = *(u16 *)(ptr2 + 0x34);
        *(f32 *)(ptr2 + 0x70) = (*(f32 *)(*(u8 **)(ptr2 + 0x24) + 0x24) *
                                 (*(f32 *)(arg0 + 0x70) / *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24)));
        value4 = *(u8 *)(arg0 + 0x30);
        *(u16 *)(ptr2 + 0x34) = (value3 | 0x102);
        *(u8 *)(ptr2 + 0x30) = value4;
        *(u8 *)(ptr2 + 0x20) = 1;
        value5 = *(u16 *)(arg0 + 0x32);
        *(u8 *)(ptr2 + 0x31) = 1;
        *(u16 *)(ptr2 + 0x32) = value5;
        *(u8 **)(ptr2 + 0xB8) = arg0;
        *(s64 *)(ptr2 + 0x38) = *(s64 *)(arg0 + 0x38);
        scalar6 = func_004748C0(*(vu0_q *)(arg0 + 0x10), 4, arg0, 0.5f, 64.0f);
        if (scalar6 == 0.0f) {
            *(vu0_q *)(ptr2 + 0x10) = *(vu0_q *)(arg0 + 0x10);
            *(vu0_q *)(ptr2 + 0xC0) = *(vu0_q *)(arg0 + 0xC0);
            *(vu0_q *)(ptr2 + 0xD0) = *(vu0_q *)(arg0 + 0xD0);
            *(vu0_q *)(ptr2 + 0xE0) = *(vu0_q *)(arg0 + 0xE0);
        } else {
            vec7 = *(vu0_q *)(arg0 + 0x10);
            weight = vu0_ones();
            vec8 = vu0_copy(weight);
            *(vu0_q *)(ptr2 + 0x10) = vec7;
            *(vu0_q *)(ptr2 + 0x10) = vu0_set_zf(vec7, scalar6);
            up = (vu0_q *)(ptr2 + 0xE0);
            vec9 = D_L01_00242480;
            vu0_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10),
                               vu0_sum_xyz(vu0_square(vec9), weight), vec9);
            *up = *(vu0_q *)(scratch + 0x20);
            right = (vu0_q *)(ptr2 + 0xD0);
            vec10 = *(vu0_q *)(arg0 + 0xC0);
            vec11 = vu0_cross_xyz(vec10, *(vu0_q *)(ptr2 + 0xE0), vec10);
            vu0_unit_direction((vu0_q *)(scratch + 0x30), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10),
                               vu0_reduce_xyz(vu0_mul(vec11, vec11), vec8), vec11);
            *right = *(vu0_q *)(scratch + 0x30);
            basis = (vu0_q *)(arg0 + 0xC0);
            front = (vu0_q *)(ptr2 + 0xC0);
            vec12 = basis[2];
            vec13 = vu0_cross_xyz(vec12, basis[1], vec12);
            vu0_unit_direction((vu0_q *)(scratch + 0x40), (vu0_q *)(scratch), (vu0_q *)(scratch + 0x10),
                               vu0_reduce_xyz(vu0_mul(vec13, vec13), vec8), vec13);
            *front = *(vu0_q *)(scratch + 0x40);
        }
        func_00470FD0(ptr2);
        func_0046D258(ptr2, 0, (arg0 + 0x10));
    }
}
