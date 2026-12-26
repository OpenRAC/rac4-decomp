#include "common.h"
#include "names/game.h"

extern void effect_has_owner_checked(s32);

/* Forwards its second argument to `effect_has_owner_checked`, then returns. */
void hero_effect_has_owner(s32 arg0, s32 arg1) {
    effect_has_owner_checked(arg1);
}
