/* cflags: -fno-opt-stack */
#include "common.h"

extern s32 func_00147638(void);
extern void func_0014A500(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_0014B278(void *arg1, void *arg2, s32 arg3, s16 arg4, f32 arg6, s32 arg5);
extern s32 func_0014D450(void *state, f32 pitch, f32 strength);
extern f32 func_0014E3B8(void *ring, void *state, f32 *energy_out);
extern void func_0014E498(void *state, void *ring, f32 *real, f32 *imaginary, s32 *length_out, s32 *offset_out, f32 frequency);
extern void func_0014E7D0(void *arg0, f32 *arg1, f32 *arg2, void *arg3, void *arg4, s32 arg5, s32 arg6, s32 *arg7, f32 *arg8);
extern void func_0014EAA0(s32 arg0, f32 *arg1, f32 *arg2);
extern f32 D_1B8450[];
extern f32 D_1B86D0[];
extern f32 D_1B8EE0[];

/* Converts 160 samples from arg0 into D_1B8450, runs the analysis, and stores results in arg1 and arg2. */
s32 func_0014DFF0(s16 *arg0, u8 *arg1, u8 *arg2)
{
    s32 sp10;
    s32 sp14;
    s32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    s32 sp28;
    u8 *p2C;
    s32 *p10;
    s32 *p14;
    s32 *sp2C;
    f32 *sp30;
    f32 *var_a0;
    f32 temp_f0;
    s16 *var_s0;
    s16 temp_v0;
    void *temp_s4;
    u8 *temp_s3;
    s32 temp_v1;
    s32 var_a1;

    var_s0 = arg0;
    temp_s3 = arg2 + 8;
    temp_s4 = *(void **)arg1;
    sp28 = *(s32 *)(arg1 + 0x48);
    sp18 = 0;
    sp14 = 0;
    func_00147638();
    if (!(*(s32 *)(arg1 + 0x28) & *(s32 *)(arg1 + 0x20))) {
        return 1;
    }
    var_a1 = 0x9F;
    var_a0 = D_1B8450;
    p2C = arg1 + 0x2C;
    p10 = &sp10;
    p14 = &sp14;
    sp2C = &sp18;
    sp30 = &sp1C;
    do {
        temp_v0 = *var_s0;
        temp_v1 = var_a1;
        var_s0 += 1;
        var_a1 -= 1;
        *var_a0 = (f32) temp_v0;
        var_a0 += 1;
    } while (temp_v1 > 0);
    func_0014A500(temp_s4, 0, 0xA0, (s32)D_1B8450);
    temp_f0 = func_0014E3B8(temp_s4, *(void **)(arg1 + 0x10), p2C);
    *(f32 *)temp_s3 = temp_f0;
    func_0014E498(*(void **)(arg1 + 0x18), temp_s4, D_1B86D0, D_1B8EE0, p10, p14, temp_f0);
    func_0014E7D0(temp_s4, D_1B86D0, D_1B8EE0, arg2, arg1, sp10, sp14, sp2C, sp30);
    func_0014B278(arg1, arg2, 0xE1, *(s16 *)(arg1 + 0x28), sp1C, sp18);
    *(f32 *)(arg1 + 0x34) = *(f32 *)temp_s3;
    *(f32 *)(arg1 + 0x30) = *(f32 *)(temp_s3 + 4);
    *(s32 *)(arg1 + 0x24) = *(s32 *)(arg1 + 0x28);
    if (*(void **)(arg1 + 0x4C) != 0) {
        func_0014D450(*(void **)(arg1 + 0x4C), *(f32 *)(arg1 + 0x2C), *(f32 *)(temp_s3 + 4));
    }
    if (*(s32 *)(arg1 + 0x44) != 0) {
        sp20 = *(f32 *)(temp_s3 + 4);
        sp24 = *(f32 *)temp_s3;
        func_0014EAA0(sp28, &sp20, &sp24);
        *(f32 *)temp_s3 = sp24;
        *(f32 *)(temp_s3 + 4) = sp20;
    }
    return 0;
}
