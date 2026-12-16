/* PAL SCES_532.85 near miss. BYTES 15/340 (11 words differ).
 * First differing words at +0x60, +0x64, +0x6C, +0x74.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004DAD90 nonmatching/pal/shared/func_L01_004DAD90.c --diff
 */
#include "common.h"

f32 func_L01_004DAD90(void *object) {
    f32 rawDenominator;
    s16 numerator;
    u8 typeWord;
    s32 selected;
    s32 type;

    type = *(u8 *)((u8 *)object + 0x20);
    typeWord = type;
    object = *(void **)((u8 *)object + 0xAC);
    if (typeWord == 5 || typeWord == 0 || typeWord == 6) {
        return 0.0f;
    }
    if (typeWord == 4) {
        return 1.0f;
    }
    if ((u32)(type - 2) < 2U) {
        selected = *(s32 *)((u8 *)object + 0x124);
        if (selected != -1)
            goto alternate;
        rawDenominator = (f32) * (s32 *)((u8 *)object + 0x104);
    divide:
        return (f32) * (s16 *)((u8 *)object + 0x116) / (f32)(s32)(rawDenominator * 50.0f);
    alternate:
        rawDenominator = (f32)selected;
        goto divide;
    }
    if (typeWord == 1) {
        return 1.0f - ((f32) * (s16 *)((u8 *)object + 0x114) /
                       (f32)(s32)((f32) * (s32 *)((u8 *)object + 0x104) * 50.0f));
    }
    return 1.0f - ((f32) * (s16 *)((u8 *)object + 0x114) /
                   (f32)(s32)((f32) * (s32 *)((u8 *)object + 0x104) * 50.0f));
}
