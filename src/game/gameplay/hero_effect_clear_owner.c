#include "common.h"
#include "names/game.h"

extern void effect_detach_owner(s32 arg0);

/* Forwards its second argument to `effect_detach_owner`, then returns. */
void hero_effect_clear_owner(s32 arg0, s32 arg1) {
    effect_detach_owner(arg1);
}
