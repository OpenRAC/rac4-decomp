#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 vehicle_emit_wreck_effects(s32 a0, void *a1, s32 a2, void *a3);
s32 walker_wreck_fire_joints = 0;

// Call the class callback for the object; if it yields a target, run `vehicle_emit_wreck_effects` with flag 9 set.
void walker_emit_wreck_effects(u8 *arg0) {
    s32 r = (*(s32 (**)(s32))(*(u8 **)(*(u8 **)(arg0 + 0xAC) + 0x4C) + 8))(*(s32 *)(arg0 + 0xB8));

    if (r != 0) {
        arg0[0x67] = 9;
        vehicle_emit_wreck_effects(r, arg0, 4, &walker_wreck_fire_joints);
        arg0[0x67] = 0;
    }
}
