/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

void hero_set_point_height(s32 a0, s32 a1, s32 a2, f32 a3);
void hero_set_ground_length(s32 a0, s32 a1, s32 a2, f32 a3);
void hero_scale_point_sideways(s32 a0, s32 a1, s32 a2, f32 a3);

s32 hero_scale_point_height(s32, s32, s32, f32);

/* Sets the push given to the hero by a hit: sets its ground-plane length to side and its height
   to up, or, when scale is set, scales its sideways and height parts by those values. */
void hero_shape_knockback(s32 hero, s32 push, f32 side, f32 up, s32 scale) {
    if (scale != 0) {
        hero_scale_point_sideways(hero, push, push, side);
        hero_scale_point_height(hero, push, push, up);
        return;
    }
    hero_set_ground_length(hero, push, push, side);
    hero_set_point_height(hero, push, push, up);
}
