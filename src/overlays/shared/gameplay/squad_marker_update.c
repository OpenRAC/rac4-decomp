/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct SquadMarkerPvars {
    char _p0[0x28];
    void *f28;
    char _p2C[0x24];
    s32 f50;
    f32 f54;
    s32 f58;
} SquadMarkerPvars;
typedef struct Moby {
    char _p0[0x10];
    vu0_q position;
    u8 state;
    char _p21[0xF];
    u8 f30;
    char _p31;
    s16 f32;
    u16 mode_flags;
    u16 f36;
    char _p38[0x74];
    SquadMarkerPvars *pvars;
} Moby;
typedef struct Squad {
    char _p0[0x1D0];
    Moby *members[4];
} Squad;
typedef struct Hero {
    char _p0[0x2C8];
    f32 ground_height;
} Hero;

extern vu0_q cameras[];
extern Hero *hero_pointers[];
extern Squad *squad_get(void);

static __inline__ s32 less(f32 a, f32 b) {
    s32 r = a < b;
    return r;
}

static __inline__ f32 flat_distance_squared(vu0_q a, vu0_q b) {
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum[1];
    sum[0] = vu0_sum_xy(vu0_mul(delta, delta));
    return vu0_read_x(sum[0]);
}

// Updates the marker of a squad: shows it the first time, then keeps it at the way point, at the height of the nearest member or just above the hero when there is none.
void squad_marker_update(Moby *moby) {
    SquadMarkerPvars *vars = moby->pvars;

    if (moby->state == 0) {
        moby->f30 = 0xFF;
        moby->mode_flags |= 0x20;
        moby->f32 = 0;
        vars->f54 = 16.0f;
        vars->f58 = 0x28;
        vars->f28 = &vars->f50;
        moby->state = 1;
        moby->f36 |= 0x10;
    } else {
        Moby *closest = 0;
        s32 i;

        moby->position = cameras[0];
        for (i = 0; i < 4; i++) {
            Moby *member = squad_get()->members[i];

            if (member != 0) {
                if (closest == 0) {
                    closest = member;
                } else if (less(flat_distance_squared(moby->position, member->position), flat_distance_squared(moby->position, closest->position))) {
                    closest = member;
                }
            }
        }
        if (closest != 0) {
            moby->position = vu0_set_z(moby->position, vu0_float_x(vu0_lane_z(closest->position)));
        } else {
            moby->position = vu0_set_z(moby->position, vu0_float_x(hero_pointers[0]->ground_height + 1.0f));
        }
    }
}
