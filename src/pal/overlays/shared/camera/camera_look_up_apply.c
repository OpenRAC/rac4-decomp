#include "pal/player_effect.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

/* While the player's look-up weight is non-zero, raises the follow camera's look height by 0.35
   times the weight and queues the decay. From rac3-decomp's func_L03_003DA058. */
void camera_look_up_apply(s32 player) {
    f32 v;
    v = ((PalPlayerEffectSlot *)cameras)[player].effect.fC;
    if (v != 0.0f) {
        camera_set_look_height(player, 1, v * 0.35f + 0.0f, 0.005f);
        camera_view_callback_add(player, camera_look_up_decay);
    }
}
