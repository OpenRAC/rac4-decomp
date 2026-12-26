/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 hero_update_timed_anim_layer(s32);
s32 hero_update_weapon_anim_layers();
s32 hero_update_aim_frame(s32);

/* Updates the hero's animation layers and the aim frame that goes with them. */
void hero_update_anim_layers(s32 hero) {
    hero_update_weapon_anim_layers();
    hero_update_aim_frame(hero);
    hero_update_timed_anim_layer(hero);
}
