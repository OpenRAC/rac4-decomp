#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 cannon_boss_is_destroyed(void);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern void moby_motion_update(u8 *);

// Unless `cannon_boss_is_destroyed` returns non-zero, counts up the halfword at +0x6A (stopping at
// 0xFFFF), calls `joint_layer_update` on +0x4A0 of the object's +0xAC block, then `moby_motion_update`.
void cannon_boss_update_animation(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    if (cannon_boss_is_destroyed() == 0) {
        if (*(u16 *)(arg0 + 0x6A) <= 0xFFFE) {
            *(u16 *)(arg0 + 0x6A) += 1;
        }
        joint_layer_update(arg0, vars + 0x4A0, 2, 0.0432f, 0.43200004f);
        moby_motion_update(arg0);
    }
}
