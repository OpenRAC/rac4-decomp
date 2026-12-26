#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_13.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xC];
    s32 lower_cuboid;
    s32 upper_cuboid;
    u8 pad14[0x10];
    f32 travel_height;
} LiftVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x38];
    s16 f6E;
    u8 pad70[0x3C];
    LiftVars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x30];
    union { vu0_q q; f32 f[4]; } position;
    u8 pad40[0x40];
} Cuboid;

extern struct { Cuboid *f0; } level_cuboids;
extern void moby_set_state(Moby *, s32, s32);
extern void moby_update_bounds(Moby *);

/* Sets a lift up: puts it at its lower cuboid and keeps the height up to the other one. */
s32 lift_init_l13(Moby *moby) {
    LiftVars *vars = moby->pvars;
    Cuboid *low;
    f32 height;

    moby_set_state(moby, 1, -1);
    moby->f6E = -1;
    if (vars->lower_cuboid != 0 && vars->upper_cuboid != 0) {
        low = level_cuboids.f0 + vars->lower_cuboid;
        moby->position = low->position.q;
        height = vu0_lane_z(low->position.q);
        vars->travel_height = (vars->upper_cuboid + level_cuboids.f0)->position.f[2] - height;
        moby_update_bounds(moby);
        moby->f31 = 0;
        moby->mode_flags |= 0x105;
    }
    return 1;
}
