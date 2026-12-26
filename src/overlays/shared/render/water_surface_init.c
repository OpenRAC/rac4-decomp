#include "common.h"
#include "names/levels.h"

extern void moby_set_state_level(void *, s32, s32);
extern void water_surface_setup_waves(void *);
extern void water_surface_calc_reflection_scale(void *);
extern void water_surface_calc_fog_ramp(void *);
extern void water_surface_build_gs_state(void *);

// Move to state 1 (-1), set the +0x30 byte to 0xFF, clear the linked object's
// first word when it is set and its +0x33 byte is below 0x10, then run the four
// setup calls.
void water_surface_init(void *object) {
    s32 *linked;
    moby_set_state_level(object, 1, -1);
    *(u8 *)(object + 0x30) = -1;
    linked = *(s32 **)(object + 0xAC);
    if (linked[0] >= 0 && *(u8 *)((u8 *)linked + 0x33) < 0x10) linked[0] = -1;
    water_surface_setup_waves(linked);
    water_surface_calc_reflection_scale(linked);
    water_surface_calc_fog_ramp(linked);
    water_surface_build_gs_state(linked);
}
