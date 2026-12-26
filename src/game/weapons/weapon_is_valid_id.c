#include "common.h"
#include "names/game.h"

/* Returns 1 when the value lies between 1 and 31. */
s32 weapon_is_valid_id(s32 weapon) {
    return (u32) (weapon - 1) < 0x1FU;
}
