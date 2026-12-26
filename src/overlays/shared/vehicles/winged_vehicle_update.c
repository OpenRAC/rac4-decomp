#include "common.h"
#include "names/levels.h"

extern s32 hoverbike_is_lost_to_hazard(void *actor);
extern void vehicle_emit_wreck_effects(s32, void *, s32, void *);
extern void winged_vehicle_bend_joints(void *);
extern void winged_vehicle_tilt_wings(void *);
extern void winged_vehicle_bend_wings(void *);
extern void winged_vehicle_sink(void *, void *);
extern u8 D_003A5E30[];

// Runs the per-frame update steps for an actor, with one optional step gated on its state byte.
void winged_vehicle_update(void *moby)
{
    s32 vehicle;
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    vehicle = *(s32 *)(pvars + 0x170);
    if (hoverbike_is_lost_to_hazard(moby) != 0) {
        winged_vehicle_sink(moby, pvars);
    }
    if (*(u8 *)((u8 *)moby + 0x67) == 9) {
        vehicle_emit_wreck_effects(vehicle, moby, 5, D_003A5E30);
    }
    winged_vehicle_bend_joints(moby);
    winged_vehicle_tilt_wings(moby);
    winged_vehicle_bend_wings(moby);
}
