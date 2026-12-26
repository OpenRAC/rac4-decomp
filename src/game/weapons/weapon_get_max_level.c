#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 game_is_challenge_mode(void);
extern s32 weapon_level_entry_ids[];

/* Returns the highest upgrade level of a weapon, counting from 0: 98 when `game_is_challenge_mode` is true,
   else set by where its ten-entry table ends. */
s32 weapon_get_max_level(s32 weapon) {
    s32 i;
    s32 *entry;

    if (game_is_challenge_mode() != 0) {
        return 0x62;
    }
    entry = (s32 *)((char *)weapon_level_entry_ids + weapon * 0x28);
    for (i = 0; i < 10; i++) {
        if (*entry == 0) {
            return i - 1;
        }
        if (i == 9) {
            return 9;
        }
        entry++;
    }
    return -1;
}
