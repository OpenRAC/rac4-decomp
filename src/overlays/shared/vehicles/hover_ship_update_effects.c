#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
s32 hover_ship_animate_parts(void);
s32 hover_ship_wreck_effect_joints = 0;
void vehicle_emit_wreck_effects(s32, void *, s32, void *);
/* Updates the hover ship's moving parts and calls `vehicle_emit_wreck_effects` with its vehicle and moby. */
void hover_ship_update_effects(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 vehicle = *(s32 *)(vars + 0x170);
    hover_ship_animate_parts();
    vehicle_emit_wreck_effects(vehicle, moby, 4, &hover_ship_wreck_effect_joints);
}
