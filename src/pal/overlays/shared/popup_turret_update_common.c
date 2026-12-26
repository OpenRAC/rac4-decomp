#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void moby_update_tint(u8 *, s32);
extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern void moby_update_status_effects(u8 *);

// Outside states 7 and 9: calls `moby_update_tint`, `recent_weapons_try_add_level`(5) when bit 0 of +0x34 is
// clear, copies the position to the object at +0x2C0 of its block, then `joint_layer_update`
// on +0x2F0 and `moby_update_status_effects`.
void popup_turret_update_common(u8 *arg0) {
    u8 *vars;
    u8 *other;

    if (arg0[0x20] == 9 || arg0[0x20] == 7) {
        return;
    }
    vars = *(u8 **)(arg0 + 0xAC);
    moby_update_tint(arg0, 0);
    if ((arg0[0x34] ^ 1) & 1) {
        recent_weapons_try_add_level(arg0, 5, -1);
    }
    other = *(u8 **)(vars + 0x2C0);
    if (other != NULL) {
        *(u128 *)(other + 0x10) = *(u128 *)(arg0 + 0x10);
    }
    joint_layer_update(arg0, vars + 0x2F0, 5, 0.0432f, 0.43200004f);
    moby_update_status_effects(arg0);
}
