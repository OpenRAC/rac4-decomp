/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -ffast-math @divpad */
/* PAL SCES_532.85 near miss. BYTES 82/492 (43 words differ).
 * First differing words at +0x0, +0x4, +0x8, +0x10.
 * Review frame layout and saved registers.
 * Reproduce with python3 tools/check_func.py --version pal func_00494418 nonmatching/pal/game/func_00494418.c --diff
 */
#include "vu0.h"

extern u8 *func_00491450(s32);
extern s32 func_00472E40(s32);
extern u8 *D_00270B6C[];
extern void func_00494608(void);

u8 *func_00494418(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 f0, f32 f1, f32 f2) {
    s32 value0;
    u8 *ptr1, *data;
    vu0_q vec2;
    s32 value3;
    f32 scalar4;
    vu0_q vec5;

    ptr1 = func_00491450(85);
    if (ptr1 != 0) {
        vec2 = *(vu0_q *)(arg0);
        *(u8 *)(ptr1 + 0x1) = 0;
        *(f32 *)(ptr1 + 0xC) = f0;
        *(vu0_q *)(ptr1 + 0x10) = vec2;
        *(s32 *)(ptr1 + 0x4) = ((arg5 << 24) | arg3);
        *(u8 *)(ptr1 + 0x9) = 68;
        *(vu0_q *)(ptr1 + 0x10) = vu0_set_w(vec2, vu0_upper(((u64)(u32)vu0_bits((f32)(arg7)) << 32)));
        *(u8 *)(ptr1 + 0x3) = 72;
        value3 = func_00472E40(255);
        scalar4 = (f32)(arg2);
        *(u8 *)(ptr1 + 0x8) = value3;
        *(u8 *)(ptr1 + 0x2) = *(u8 *)(D_00270B6C[0]);
        value0 = abs_asm(arg2);
        data = ptr1 + 0x20;
        vec5 = *(vu0_q *)(arg1);
        *(f32 *)(data + 0x0) = vec_x(vec5);
        *(f32 *)(data + 0x4) = vec_y(vec5);
        *(f32 *)(data + 0x8) = vec_z(vec5);
        *(f32 *)(data + 0xc) = f2;
        *(u8 *)(data + 0x15) = arg4;
        *(f32 *)(data + 0x18) = (f32)(arg5);
        *(f32 *)(data + 0x10) = ((f1 - f0) / scalar4);
        *(u16 *)(data + 0x16) = (s32)(((1.0f < (((f32)((arg6 - arg5)) / scalar4) * 0.0500000007f)
                                            ? 1.0f
                                            : (((f32)((arg6 - arg5)) / scalar4) * 0.0500000007f)) *
                                       32767.0f));
        *(u16 *)(ptr1 + 0xA) = value0;
        *(u8 **)(data + 0x1c) = ((u8 *)func_00494608);
    }
    return ptr1;
}
