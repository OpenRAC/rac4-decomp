#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern Type1 mp_game_setting_table[];

/* Gets the bit mask of a game setting and the position of its lowest set bit, or -1 when the
   mask is empty. C adapted from rac3-decomp's func_L39_006CC1C0. */
void mp_game_settings_mask_shift(s32 setting, s32 *out_mask, s32 *out_shift) {
    s32 i;
    s32 mask;

    i = 0;
    mask = mp_game_setting_table[setting].f8;
    *out_mask = mask;
    *out_shift = -1;
    if (!(mask & 1)) goto next;
    *out_shift = 0;
    return;
    for (;;) {
next:
        i++;
        if (i >= 32) return;
        if (!(((long)(u32)mp_game_setting_table[setting].f8 >> i) & 1)) continue;
        *out_shift = i;
        return;
    }
}
