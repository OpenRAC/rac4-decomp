#include "common.h"
#include "names/pal/levels.h"

extern void ui_player_set_lock_owner_default_mp_menu(f32, f32);

/* Moves a moby with a step of 1/6 while turning it to the given yaw; the moby and goal are
   passed on in the registers they arrived in. */
void jumping_bot_walk_toward(f32 yaw) {
    ui_player_set_lock_owner_default_mp_menu(0.200000018f, yaw);
}
