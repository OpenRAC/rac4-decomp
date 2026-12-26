#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Returns 1 if the flag byte at `omega_mod_unlock_flags_short` + index is set or the callee reports success, else 0. */
extern s32 game_is_challenge_mode();
extern u8 omega_mod_unlock_flags_short[];

s32 vendor_omega_mod_is_unlocked(s32 index) {
    s32 result;
    u8 *flag;

    flag = omega_mod_unlock_flags_short + index;
    result = 0;
    if ((*flag != 0) || (game_is_challenge_mode(flag) != 0)) {
        result = 1;
    }
    return result;
}
