#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006CC2E8 (src/levels/39_multiplayer_menu/L39_006CC1C0.c, GPL-3.0), the same code in both games. */

extern void mp_game_settings_mask_shift(s32 arg0, s32 *arg1, s32 *arg2);
extern s32 mp_game_settings_insert_bits(s32, s32, s32);
/* Writes a value into the bit field of a game setting in a packed word. */
s32 mp_game_settings_insert_bits(s32 setting, s32 word_address, s32 value)
{
    s32 mask_shift[2];
    s32 *word = (s32 *)word_address;
    mp_game_settings_mask_shift(setting, &mask_shift[0], &mask_shift[1]);
    *word = (*word & ~mask_shift[0]) | (value << mask_shift[1]);
}
