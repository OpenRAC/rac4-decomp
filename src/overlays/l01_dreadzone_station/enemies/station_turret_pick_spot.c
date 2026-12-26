/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"


typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x480];
    vu0_q spot;
    u8 pad490[0x220];
    Moby *members[6];
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[8];
    Moby *parent;
    s16 oclass;
};

extern s32 D_00222B50[2];

extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);

/* The square of the distance between two points on the ground. */
static __inline__ f32 flat_square(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_xy(vu0_mul(way, way));
    return vu0_read_x(saved[0]);
}

static __inline__ vu0_q set_two(vu0_q v, vu0_q x, vu0_q y) {
    v = vu0_set_x(v, x);
    return vu0_set_y(v, y);
}

/* Puts a point on a circle round the origin and gives the square of its length. */
static __inline__ f32 pick_spot(vu0_q *spot, f32 angle, f32 range, vu0_q ones) {
    f32 pair[2];
    vu0_q saved[1];
    s32 vf15, acc;

    vu0_sin_cos(angle, pair, vf15);
    *spot = set_two(*spot, vu0_float_x(range * pair[1]), vu0_float_x(range * pair[0]));
    saved[0] = vu0_sum_acc(vu0_mul(*spot, *spot), ones, acc);
    return vu0_read_x(saved[0]);
}

/* Picks a random spot on a ring round the parent that is clear of the other
 * members of its group and of the spots they have chosen, and stores it. */
s32 station_turret_pick_spot(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q spot = *(vu0_q *)D_00222B50;
    s32 i, j;

    if (moby->parent != 0) {
        Vars *boss_vars = moby->parent->vars;
        vu0_q ones = vu0_ones();

        for (i = 0; i < 8; i++) {
            f32 angle = rand_angle();
            f32 range = rand_range(9.0f, 18.0f);

            if (pick_spot(&spot, angle, range, ones) < 25.0f) {
                continue;
            }
            spot = vu0_add_xyz(spot, moby->parent->pos);
            for (j = 0; j < 6; j++) {
                Moby *other = boss_vars->members[j];

                if (other != 0 && other->oclass == 0x2689 && other->state != 0xFE && other->state != 0xFD &&
                    other->state != 0 && other->state < 4 && other != moby) {
                    Vars *theirs = other->vars;

                    if (!(flat_square(spot, other->pos) < 25.0f) &&
                        (other->state != 1 || !(flat_square(spot, theirs->spot) < 25.0f))) {
                        vars->spot = spot;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
