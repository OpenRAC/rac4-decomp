/* cflags: -mvu0-use-vf0-vf4 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct { vu0_q q; } Vector;
typedef struct Vars {
    char _p0[0x50];
    vu0_q f50;
} Vars;
typedef struct Moby {
    char _p0[0xAC];
    Vars *pvars;
} Moby;
typedef struct TetherBeamTrail {
    char _p0[0x10];
    vu0_q start_position;
    vu0_q start_velocity;
    char _p30[0x18];
    u8 is_started;
    char _p49[7];
    vu0_q end_position;
    vu0_q end_velocity;
} TetherBeamTrail;

u32 tether_beam_spark_colors = 0x80805040;
extern u32 D_002215F4[];
extern s32 rand_below(s32);
extern void particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

/* A vector scaled. */
static __inline__ vu0_q scaled(const vu0_q *v, vu0_q scale) {
    return vu0_scale_xyz(*v, scale);
}


/* Places the two ends of a trail and their speeds, with a spark at each end when the trail is new, and adds the speed of its owner. */
void tether_beam_set_trail_ends(Moby *moby, TetherBeamTrail *trail, Vector start, Vector end, Vector startSpeed, Vector endSpeed) {
    Vars *vars = moby->pvars;

    trail->start_position = start.q;
    trail->end_position = end.q;
    if (trail->is_started == 0) {
        vu0_q none = vu0_zero_held();

        particle_spawn_flat_ring(&start.q, 2, 0.4f, 0.4f, tether_beam_spark_colors, 0, rand_below(5), none, 0.0f, 0);
        particle_spawn_flat_ring(&end.q, 2, 0.4f, 0.4f, D_002215F4[0], 0, rand_below(5), none, 0.0f, 0);
    }
    trail->start_velocity = scaled(&startSpeed.q, vu0_const_x(0x3FA66666));
    trail->start_velocity = vu0_add_xyz(trail->start_velocity, scaled(&vars->f50, vu0_const_x(0x40800000)));
    trail->end_velocity = scaled(&endSpeed.q, vu0_const_x(0x3FA00000));
    trail->end_velocity = vu0_add_xyz(trail->end_velocity, scaled(&vars->f50, vu0_const_x(0xC0800000)));
}
