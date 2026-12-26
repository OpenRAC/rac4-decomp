/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 hero_trail_push(s32);
s32 hero_trail_point_due();

/* Adds a point to the hero's trail when one is due. */
void hero_trail_update(s32 hero) {
    if (hero_trail_point_due() != 0) {
        hero_trail_push(hero);
    }
}
