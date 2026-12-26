#include "common.h"
#include "names/game.h"

extern void effect_attach_owner(s32 arg0, s32 arg1);

/* Passes its second and third arguments to `effect_attach_owner`, which makes the moby the owner of the
   effect object. The first argument is unused. */
void hero_attach_effect_owner(s32 unused, s32 owner_moby, s32 target) {
    effect_attach_owner(owner_moby, target);
}
