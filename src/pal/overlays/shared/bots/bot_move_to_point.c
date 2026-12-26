/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

extern void ui_player_set_lock_owner_default_mp_menu(void *, vu0_q, f32, f32);
extern void moby_mover_fly_to(void *, vu0_q, f32, f32);

/* Moves the object towards the target, faster when the +0x614 byte of its variables is set. */
void bot_move_to_point(void *object, vu0_q target, f32 heading)
{
    if (*(*(u8 **)((u8 *)object + 0xAC) + 0x614) != 0) {
        moby_mover_fly_to(object, vu0_add_z(target, vu0_const_x(0x40000000)), 0.22000001f, heading);
    } else {
        ui_player_set_lock_owner_default_mp_menu(object, target, 0.14000002f, heading);
    }
}
