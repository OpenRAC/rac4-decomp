#include "common.h"
#include "names/game.h"

extern void moby_resolve_hit(s32, s32, s32 *, s32 *, s32 *, s32);

/* Runs the hit resolution for a moby and keeps only the damage; the other outputs go to a local
   scratch buffer. */
void moby_resolve_hit_damage(s32 moby, s32 damage, s32 hit) {
    s32 scratch[8];
    moby_resolve_hit(moby, damage, &scratch[1], &scratch[4], &scratch[0], hit);
}
