/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 hero_trail_push(s32);
s32 func_L00_005DCC30();

/* Adds a point to the hero's trail when one is due. */
void hero_trail_update(s32 hero) {
    if (func_L00_005DCC30() != 0) {
        hero_trail_push(hero);
    }
}
