#include "common.h"
#include "names/game.h"

extern s32 effect_has_owner_checked(s32);

/* Forwards its second argument to `effect_has_owner_checked` and returns its result. */
s32 hero_effect_has_owner(s32 arg0, s32 arg1) {
    return effect_has_owner_checked(arg1);
}
