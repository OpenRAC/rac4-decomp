#include "pal/deferred_callback_queue.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s64 func_L01_004B9EC0(int arg0);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern s32 moby_motion_update(u8 *);

void func_L01_004B8520(u8 *arg0) {
    u8 *vars;

    if (func_L01_004B9EC0((s32)arg0) == 0) {
        vars = *(u8 **)(arg0 + 0xAC);
        joint_layer_update(arg0, vars + 0x490, 1, 0.0432f, 0.43200004f);
        joint_layer_update(arg0, vars + 0x510, 2, 0.0432f, 0.43200004f);
        if (arg0[0x20] == 0x11) {
            *(s32 *)(vars + 0x54) &= ~0x100;
        }
        moby_motion_update(arg0);
        if (arg0[0x20] == 0x11) {
            *(s32 *)(vars + 0x54) |= 0x100;
        }
        if (vars[0x482] == 0) {
            func_L01_005767F8(func_L01_004BAA40, arg0, 0);
        }
    }
}
