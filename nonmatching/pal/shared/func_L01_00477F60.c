/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 97/720 (31 words differ).
 * First differing words at +0x14, +0x24, +0x2C, +0x30.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00477F60 nonmatching/pal/shared/func_L01_00477F60.c --diff
 */
#include "vu0.h"

extern void func_L01_00656E10(u8 *, u8 *, vu0_q);
extern void func_L01_00656928(u8 *);
extern u8 D_L01_002302C0[];
extern u8 D_L01_003A99B0[];
extern void func_L01_00477200(u8 *, u8 *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32,
                              f32);
extern u8 D_L01_003A9AB8[];
extern u8 D_L01_003A9B68[];
extern void func_L01_00477728(u8 *, u8 *, vu0_q, f32, f32);
extern void func_L01_00477A00(u8 *, u8 *, vu0_q, f32, f32);

void func_L01_00477F60(u8 *arg0) {
    u8 scratch[0x70] __attribute__((aligned(16)));
    u8 *ptr1, *axis = arg0 + 0xC0;
    s32 limit;
    u8 value2;
    f32 scalar3;
    vu0_q vec4;
    u8 *ptr5;
    u8 *ptr6;
    u8 value7;
    u8 value8;
    vu0_q vec9;
    f32 scalar10;
    vu0_q vec11;
    vu0_q vec12;

    vec4 = vu0_mp_c60(0.0349065848f);
    ptr5 = (scratch + 0x00);
    ptr6 = *(u8 **)(arg0 + 0xAC);
    func_L01_00656E10(ptr5, axis,
                      vu0_sub_y_w(vu0_scale_xyz(*(vu0_q *)(axis + 0x10), vec4), vu0_clear(), vec4));
    func_L01_00656928(ptr5);
    *(vu0_q *)(ptr5 + 0x30) = *(vu0_q *)(arg0 + 0x10);
    limit = 6;
    scalar3 = ptr6[0xF4] > limit ? 1.0f : (f32)ptr6[0xF4] / limit;
    value2 = ptr6[0xF4];
    ptr1 = D_L01_002302C0;
    vec9 = vu0_sub_xyz(*(vu0_q *)(arg0 + 0x10), *(vu0_q *)(ptr1));
    scalar10 = ((f32)(value2) / 12.0f);
    vec11 = vu0_sum_scheduled_xyz(vu0_mul(vec9, vec9), vu0_ones());
    *(vu0_q *)(scratch + 0x60) = vec9;
    vu0_normalize_xyz((vu0_q *)(scratch + 0x60), (vu0_q *)(scratch + 0x40), (vu0_q *)(scratch + 0x50), vec11,
                      vec11);
    vec12 = *(vu0_q *)(scratch + 0x60);
    func_L01_00477200(arg0, D_L01_003A99B0, 6, (scratch + 0x00), 57, 0, 0x70ED, 0x2752, 16, 5.0f,
                      0.600000024f, scalar10, scalar3, 2.0f, 1.5f, 1.0f);
    func_L01_00477200(arg0, D_L01_003A9AB8, 4, (scratch + 0x00), 67, 0, 0x70ED, 0x2752, 16, 5.0f,
                      0.400000006f, scalar10, scalar3, -3.0f, 1.5f, 1.0f);
    func_L01_00477200(arg0, D_L01_003A9B68, 4, (scratch + 0x00), 67, 0, 0x70ED, 0x2752, 8, 7.0f, 0.400000006f,
                      scalar10, scalar3, -1.0f, 1.5f, 1.0f);
    func_L01_00477728(arg0, (scratch + 0x00), vec12, scalar10, scalar3);
    func_L01_00477A00(arg0, (scratch + 0x00), vec12, scalar10, scalar10);
}
