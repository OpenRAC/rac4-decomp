#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 rand_angle_pal(void);
extern void hover_drone_read_loadout(u8 *);
extern void moby_nav_target_init(u8 *, void *, s32, f32, f32);
extern void moby_unit_enable_pal(u8 *);
extern void hover_drone_place_at_start(u8 *);
extern void func_L01_004B91E0(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);

// Resets the object's block, stores its position and a random value, runs its set-up calls and
// picks state 2, 2 or 0x12, 6 by the byte at +0x60D, then calls `joint_layer_update` on +0x490 and
// +0x510.
void hover_drone_reset(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    vars[0x616] = 0;
    *(s16 *)(vars + 0x5E4) = 0;
    *(u128 *)(vars + 0x590) = *(u128 *)(arg0 + 0x10);
    *(s32 *)(vars + 0x604) = 0;
    *(f32 *)(vars + 0x600) = rand_angle_pal();
    *(s16 *)(vars + 0x5EA) = -1;
    hover_drone_read_loadout(arg0);
    moby_nav_target_init(arg0, arg0 + 0x10, 0x8000, 1.0f, 4.0f);
    moby_unit_enable_pal(arg0);
    if (vars[0x60D] != 0) {
        hover_drone_place_at_start(arg0);
        func_00474368(arg0, 2, 2);
    } else {
        func_L01_004B91E0(arg0);
        func_00474368(arg0, 0x12, 6);
    }
    joint_layer_update(arg0, vars + 0x490, 1, 0.0432f, 0.43200004f);
    joint_layer_update(arg0, vars + 0x510, 2, 0.0432f, 0.43200004f);
}
