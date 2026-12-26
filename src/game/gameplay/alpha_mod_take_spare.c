#include "common.h"
#include "names/game.h"

extern s32 alpha_mod_spare_count();

/* Removes one spare alpha mod of a kind. Returns 0 if there is none or the kind is out of range. */
s32 alpha_mod_take_spare(s32 inventory, s32 mod) {
    u32 temp_s1;
    u8 *temp_a0;

    temp_s1 = mod - 1;
    if (temp_s1 >= 8U || alpha_mod_spare_count() == 0) {
        return 0;
    }
    temp_a0 = (u8 *)(inventory + 0x21);
    temp_a0 += temp_s1;
    *temp_a0 -= 1;
    return 1;
}
