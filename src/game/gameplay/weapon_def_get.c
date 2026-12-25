#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 weapon_defs[];

/* Returns the 0xB0-byte definition record of a weapon. The second argument does not change the
   result. */
void *weapon_def_get(s32 weapon, s32 level)
{
    if (level < 3) {
        if (level >= 0) {
            return weapon_defs + weapon * 0xB0;
        }
    }
    return weapon_defs + weapon * 0xB0;
}
