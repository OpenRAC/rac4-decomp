/* Not matching yet: SIZE ours 296 / disc 308. Profile coefficient and slot checks are present. Branch and address scheduling differ.
 * Reproduce with python tools/check_func.py --version pal func_L00_006ACB58 nonmatching/pal/shared/func_L00_006ACB58.c --diff
 */
#include "common.h"
#include "pal/mask_state.h"

extern u8 D_001721E0[];
extern s32 *D_0021DE2C;
extern s32 D_0021DE98;
extern s32 D_L00_0021DFE8;

void func_L00_006ACB58(void) {
    u8 *profile = D_001721E0;
    u8 *slots = D_0021E070;
    s8 *settings = D_0021E078;
    s32 count = slots[0x1A8];
    s32 kind = slots[0x1A9];
    s32 sum = count * *(s16 *)(profile + 0x160C) + ((s16 *)(profile + 0x1644))[kind];
    s32 map = D_0021DE98;
    s16 *surcharges = (s16 *)(profile + 0x1612);
    s32 i;
    u32 extra = ((PalMaskState *)settings)->mask3C & 1;

    if (kind == 0) {
        sum += count * *(s16 *)(profile + 0x160E);
    }

    for (i = 8; i >= 0; i--) {
        if (extra) {
            sum += *surcharges;
        }
        surcharges++;
    }
    if (settings[2]) {
        sum += *(s16 *)(profile + 0x1624);
    }
    if (settings[0]) {
        sum += *(s16 *)(profile + 0x1626);
    }
    if (settings[1]) {
        sum += *(s16 *)(profile + 0x1628);
    }
    if (settings[3]) {
        sum += *(s16 *)(profile + 0x162A);
    }
    if ((u32)(map - 0x29) < 0x13) {
        sum += ((s16 *)(profile + 0x162C))[map - 0x28];
    }

    if (*(s16 *)(profile + 0x160A) < sum) {
        D_L00_0021DFE8 = 30;
    } else if (*D_0021DE2C < 2) {
        D_L00_0021DFE8 = 60;
    } else {
        D_L00_0021DFE8 = 30;
    }
}
