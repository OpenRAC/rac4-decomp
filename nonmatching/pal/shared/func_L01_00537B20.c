/* cflags: -fno-schedule-insns */
/* Not matched: PAL SCES_532.85.
 * BYTES 66/136 (27 words differ) with -fno-schedule-insns.
 * Address formation, register assignments and loop scheduling differ.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00537B20 nonmatching/pal/shared/func_L01_00537B20.c --diff.
 */
#include "pal/player_effect.h"

extern s32 D_L01_00222A80[];
extern PalPlayerEffectCallback D_L01_0023C010[][16];

void func_L01_00537B20(s32 index, PalPlayerEffectCallback callback)
{
    s32 *counts = D_L01_00222A80;
    s32 count = counts[index];
    s32 i;
    PalPlayerEffectCallback *entry;

    if (count >= 16) {
        return;
    }
    entry = D_L01_0023C010[index];
    for (i = 0; i < count; ++i, ++entry) {
        if (*entry == callback) {
            return;
        }
    }
    D_L01_0023C010[index][counts[index]++] = callback;
}

/* Verified addresses in the other PAL overlays.
 * level_02 D_L01_00222A80 00222500
 * level_02 D_L01_0023C010 00238B90
 * level_04 D_L01_00222A80 00222480
 * level_04 D_L01_0023C010 00238B10
 * level_05 D_L01_00222A80 00222880
 * level_05 D_L01_0023C010 00238F50
 * level_06 D_L01_00222A80 00222300
 * level_06 D_L01_0023C010 00238990
 * level_07 D_L01_00222A80 00222300
 * level_07 D_L01_0023C010 00238950
 * level_08 D_L01_00222A80 00222380
 * level_08 D_L01_0023C010 002389D0
 * level_10 D_L01_00222A80 00222600
 * level_10 D_L01_0023C010 00238CD0
 * level_11 D_L01_00222A80 00222400
 * level_11 D_L01_0023C010 00238A50
 * level_13 D_L01_00222A80 00222600
 * level_13 D_L01_0023C010 00238CD0
 * level_14 D_L01_00222A80 00222500
 * level_14 D_L01_0023C010 00238B90
 * level_15 D_L01_00222A80 00222400
 * level_15 D_L01_0023C010 00238B10
 * level_41 D_L01_00222A80 00222500
 * level_41 D_L01_0023C010 00238B50
 */
