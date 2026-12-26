#include "common.h"
#include "names/game.h"

void effect_clear_owner();                                  /* extern */

/* Clears the owner of the effect object, if there is one. */
void effect_detach_owner(s32 effect) {
    if (effect != 0) {
        effect_clear_owner();
    }
}
