#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 weapon_level_mods[];

/* Word at arg0 * 0x28 + arg1 * 4 in the table at `weapon_level_mods`. */
s32 weapon_get_level_mod(s32 arg0, s32 arg1) {
    s32 offset = arg1 * 4;

    offset += arg0 * 0x28;
    return *(s32 *)(weapon_level_mods + offset);
}
