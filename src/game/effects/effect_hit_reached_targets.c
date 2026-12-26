#include "common.h"
#include "names/game.h"
s32 effect_draw_target_mark(void *, s32);                 /* extern */
void moby_set_state(void *, s32, s32);    /* extern */

/* Checks up to eight stored targets and handles each one that the growing radius has reached,
   then clears its slot. When no targets are left the moby goes to state 4. */
void effect_hit_reached_targets(void *moby) {
    f32 radius;
    f32 radius_squared;
    s32 target;
    s32 i;
    s32 all_clear;
    void *vars;
    void *slot;

    i = 7;
    all_clear = 1;
    vars = (*(void **)((u8 *)(moby) + 0xAC));
    radius = (*(f32 *)((u8 *)(vars) + 0x6C));
    slot = vars;
    radius_squared = radius * radius;
    do {
        target = (*(s32 *)((u8 *)(slot) + 0));
        if (target != 0) {
            all_clear = 0;
            if ((*(f32 *)((u8 *)(slot) + 0x20)) < radius_squared) {
                effect_draw_target_mark(moby, target);
                (*(s32 *)((u8 *)(slot) + 0)) = 0;
            }
        }
        i -= 1;
        slot += 4;
    } while (i >= 0);
    if (all_clear != 0) {
        moby_set_state(moby, 4, -1);
    }
}
