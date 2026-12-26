#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void hover_drone_reset(u8 *);
extern void moby_launch_forward(u8 *, f32, f32);
extern void moby_start_action_pal(u8 *, s32, void *, s32, s32, s32, f32);
extern void func_00474368(u8 *, s32, s32);
extern void hover_drone_jump_anim_callback(void);

// Calls `hover_drone_reset`; for arg1 1 (which also sets 0xC00 in +0x50 of the object's +0xAC
// block) and 0, calls `moby_launch_forward` with the two floats at arg2 times 0.02, registers
// `hover_drone_jump_anim_callback` through `moby_start_action_pal` and sets state 1, 1.
void hover_drone_handle_message(u8 *arg0, s32 arg1, f32 *arg2) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    hover_drone_reset(arg0);
    switch (arg1) {
    case 1:
        *(s32 *)(vars + 0x50) |= 0xC00;
        moby_launch_forward(arg0, arg2[0] * 0.020000001f, arg2[1] * 0.020000001f);
        moby_start_action_pal(arg0, 7, (void *)hover_drone_jump_anim_callback, 0, 0, 0, 4.5f);
        func_00474368(arg0, 1, 1);
        break;
    case 0:
        moby_launch_forward(arg0, arg2[0] * 0.020000001f, arg2[1] * 0.020000001f);
        moby_start_action_pal(arg0, 7, (void *)hover_drone_jump_anim_callback, 0, 0, 0, 4.5f);
        func_00474368(arg0, 1, 1);
        break;
    }
}
