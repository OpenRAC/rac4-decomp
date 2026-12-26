#include "common.h"
#include "names/levels.h"

typedef struct HoverVehicleVars {
    char pad0[0x335];
    u8 f5AA;
} HoverVehicleVars;

typedef struct Outer {
    char pad0[0xAC];
    HoverVehicleVars *vars;
} Outer;

/* Returns true when the byte at +0x335 of the moby's private data is zero. */
s32 hover_vehicle_can_exit(Outer *moby) {
    return moby->vars->f5AA == 0;
}
