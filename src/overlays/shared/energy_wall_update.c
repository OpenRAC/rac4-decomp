#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern void func_004E6440(void *);
extern void func_L00_005B0038(void *, void *, void *);
extern void boundary_circle_push_heroes(void *);
extern void moby_set_state_level(void *, s32, s32);
extern void energy_wall_draw_bands(void *);
extern s32 draw_callbacks;

/* Per-frame update: in state 0 initializes and enters state 1; in state 1 runs its logic and
   queues its draw callback. */
void energy_wall_update(void *moby) {
    switch (*((u8 *)moby + 0x20)) {
    case 0:
        func_004E6440(moby);
        moby_set_state_level(moby, 1, -1);
        break;
    case 1:
        boundary_circle_push_heroes(moby);
        func_L00_005B0038(&draw_callbacks, energy_wall_draw_bands, moby);
        break;
    }
}
