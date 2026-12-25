#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 current_level;


/* Returns 1 when the current level is from 21 to 35. */
s32 level_is_current_21_to_35(void) {
    return (u32) (current_level - 0x15) < 0xFU;
}
