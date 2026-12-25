#include "common.h"
#include "names/levels.h"

// Extract field arg0 of arg1: mask and shift from `mp_game_settings_mask_shift`.

extern void mp_game_settings_mask_shift(s32 arg0, s32 *arg1, s32 *arg2);

/* Extracts the bit field of a game setting from a packed word. */
s32 mp_game_settings_extract_bits(s32 setting, s32 word) {
    s32 mask_shift[2];

    mp_game_settings_mask_shift(setting, &mask_shift[0], &mask_shift[1]);
    return (word & mask_shift[0]) >> mask_shift[1];
}
