/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 65/388 (31 words differ).
 * First differing words at +0x68, +0x6C, +0x78, +0x7C.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_005C6B78 nonmatching/pal/shared/func_L01_005C6B78.c --diff
 */
#include "vu0.h"

extern u8 *func_00491450(s32);
extern u8 *D_L01_00298A8C;
extern f32 func_00472F10(f32, f32);
extern s32 func_00472E40(s32);
extern f32 func_00472EB8(f32, f32);

u8 *func_L01_005C6B78(u8 *arg0, s32 arg1, s32 arg2, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    u8 *ptr0, *data;
    vu0_q vec1;
    f32 scalar2;
    f32 scalar3;
    f32 scalar4;
    vu0_q vec5;
    s32 value6;
    f32 scalar7;

    ptr0 = func_00491450(13);
    if (ptr0 != 0) {
        data = ptr0 + 0x20;
        vec1 = *(vu0_q *)(arg0);
        *(u8 *)(ptr0 + 0x9) = 68;
        *(f32 *)(ptr0 + 0xC) = f4;
        *(u8 *)(ptr0 + 0x3) = 72;
        *(vu0_q *)(ptr0 + 0x10) = vec1;
        *(s32 *)(ptr0 + 0x4) = arg2;
        *(u8 *)(ptr0 + 0x1) = 0;
        *(u8 *)(ptr0 + 0x8) = 0;
        *(u8 *)(ptr0 + 0x2) = *(u8 *)(D_L01_00298A8C);
        scalar2 = func_00472F10(0.0f, f0);
        scalar3 = func_00472F10(0.0f, f0);
        scalar4 = func_00472F10(0.0f, f0);
        vec5 = *(vu0_q *)(ptr0 + 0x10);
        *(u16 *)(ptr0 + 0xA) = 8;
        *(vu0_q *)(ptr0 + 0x10) = vu0_add_xyz(vec5, vu0_pack(vu0_pair(vu0_bits(scalar2), vu0_bits(scalar3)),
                                                             vu0_pair(vu0_bits(scalar4), vu0_bits(0.0f))));
        *(s32 *)(data + 0x4) = 0;
        value6 = func_00472E40(2);
        if (value6 != 0) {
            *(s32 *)(data + 0x8) = arg1;
        } else {
            *(s32 *)(data + 0x8) = (0 - arg1);
        }
        *(s32 *)(data + 0x14) = (arg2 & ~0xFF000000U);
        scalar7 = func_00472EB8(f1, f2);
        *(f32 *)(data + 0x10) = f3;
        *(f32 *)(data + 0xc) = scalar7;
    }
    return ptr0;
}
