/* Not matching yet: SIZE ours 428 / disc 444. Entry eligibility branches and secondary scan use different registers and scheduling.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0046AAC0 nonmatching/game/func_0046AAC0.c --diff
 */
#include "common.h"

extern u8 D_001F87F0[];
extern s32 func_0054AB08(s32, s32);
extern void *func_0054A998(s32);

/* Test whether a level entry is eligible for selection. */
s32 func_0046AAC0(s32 level, s32 slot)
{
    u8 *block = &D_001F87F0[((level - 1) % 20) * 0x304];
    u8 *entry = block + slot * 12;
    u8 flags = entry[8];
    s32 i;

    if (!(flags & 1)) {
        return 0;
    }
    if (level == 1 || level == 21) {
        if (slot >= 8 || (!(flags & 2) && slot != 0)) {
            return 0;
        }
        if (((s32 *)func_0054A998(func_0054AB08(level, slot)))[5]) {
            return 0;
        }
        for (i = 0; i < 8; ++i) {
            u8 *candidate = &D_001F87F0[((level - 1) % 20) * 0x304 + i * 12];
            if ((candidate[8] & 2) && !((s32 *)func_0054A998(func_0054AB08(level, i)))[5] && slot < i) {
                return 0;
            }
        }
        return 1;
    }
    if ((block[0x300] & 8) || ((s32 *)func_0054A998(func_0054AB08(level, slot)))[5]) {
        return 1;
    }
    return entry[9] == 0;
}
