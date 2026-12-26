#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 omega_mod_bits[];

s32 omega_mod_is_unlocked(void *obj, s32 n) {
    if ((u32)(n - 1) >= 8) {
        return 0;
    }
    return (((s16 *)obj)[0x2A / 2] & omega_mod_bits[n]) != 0;
}
