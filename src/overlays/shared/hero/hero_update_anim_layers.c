/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_L00_006B7EB8(s32);
s32 func_L00_006B82D0();
s32 hero_update_aim_frame(s32);

/* Updates the hero's animation layers and the aim frame that goes with them. */
void hero_update_anim_layers(s32 hero) {
    func_L00_006B82D0();
    hero_update_aim_frame(hero);
    func_L00_006B7EB8(hero);
}
