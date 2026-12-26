#include "common.h"
#include "names/game.h"

/* Returns 1 for the values 11 to 13 and 16, else 0. */
s32 weapon_is_multiplayer_only(s32 arg0) {
    if ((arg0 >= 0xB) && ((arg0 < 0xE) || (arg0 == 0x10))) {
        return 1;
    }
    return 0;
}
