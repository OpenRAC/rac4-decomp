#include "common.h"
#include "names/game.h"

extern s32 effect_has_owner(void);

/* Calls `effect_has_owner` if arg0 is non-zero, returns 0 otherwise */
s32 effect_has_owner_checked(s32 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return effect_has_owner();
}
