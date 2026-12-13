/* PAL SCES_532.85 near miss. BYTES 0/184 after relocation masking. Interface or input assumptions under review.
 * The float and integer slots for func_00497AE0 disagree with its current declaration. Reordering them adds six differing bytes.
 * Reproduce with python3 tools/check_func.py --version pal func_004B0110 nonmatching/pal/game/func_004B0110.c --diff
 */
#include "common.h"

extern u8 D_002217B0;
extern s32 func_00505B20(void);
extern u8 D_003093A0[];
extern u8 *func_00510BE8(s32);
extern u8 D_003367B8[];
extern s32 func_004A1A60(u8 *, s32);
extern void func_00497AE0(s32, s32, f32, s32, f32);

void func_004B0110(void) {
    s32 value0;
    u8 *ptr1;
    u8 *ptr2;
    f32 scalar3;
    s32 value4;
    s32 value5;

    value0 = func_00505B20();
    ptr1 = ((value0 * 100) + D_003093A0);
    ptr2 = func_00510BE8(value0);
    scalar3 = *(f32 *)(*(u8 **)(((*(u8 *)(ptr2 + 0x2FEA) << 2) + D_003367B8)) + 0x2FBC);
    if ((scalar3 == *(f32 *)(ptr1 + 0x5C)) == 0) {
        *(f32 *)(ptr1 + 0x5C) = scalar3;
        value4 = func_004A1A60(((u8 *)&D_002217B0), 5);
        value5 = func_004A1A60(((u8 *)&D_002217B0), 6);
        func_00497AE0(value4, value5, *(f32 *)(ptr1 + 0x5C), *(s32 *)(ptr1 + 0x58), 0.0f);
    }
}
