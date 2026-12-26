#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern s32 is_online_game;
s32 D_0021EDD8 = 0;
extern u8 unlock_flags[];
/* Returns 1 if the unlock flag for the id is set. Id 16 also requires `is_online_game` to be 0 and
   D_0021EDD8 to be 1. */
s32 vendor_weapon_is_unlocked(s32 unlock_id)
{
    if (unlock_id == 16) {
        if (is_online_game != 0 || D_0021EDD8 != 1)
            return 0;
    }
    return *(const u8 *)((u32)unlock_flags + (u32)unlock_id) != 0;
}
