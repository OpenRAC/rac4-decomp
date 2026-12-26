/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

/* Turns a vector from the axes of an object into those of the world. */
static __inline__ void turn(vu0_q *v, const vu0_q *m) {
    vu0_q r;
    s32 acc;

    r = vu0_turn_xyz_acc(*v, m, acc);
    *v = r;
}

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Moby;

/* The kinds of spark; one is picked at random. */
u8 D_00221CB8[4] = { 1, 3, 6, 9 };

extern s32 D_00222B50;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32,
                         f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, vu0_q);
extern s32 color_mix(s32, s32, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32,
                             f32, f32, f32, s32);

/*
 * The way of a spark in the axes of the object: only its part to the side and
 * its part up are given, the first axis is left at zero.
 */
static __inline__ vu0_q aimed(f32 side, f32 up) {
    return vu0_join(vu0_xy_mixed(0.0f, side), vu0_pair_mixed(up, 0.0f));
}

/* Throws ten sparks back along the object's first axis, then draws one flash just behind it. */
void exhaust_spark_burst_spawn(Moby *moby) {
    vu0_q position;
    vu0_q velocity;
    vu0_q start = moby->position;
    s32 i;

    start = vu0_add_xyz(start, vu0_scale_xyz(moby->basis[0], vu0_const_x(0xBF000000)));
    for (i = 0; i < 10; i++) {
        s32 life;
        s32 colour;
        s32 dir;
        f32 size;
        f32 side;
        f32 up;

        position = vu0_add_xyz(start, vu0_scale_xyz(moby->basis[0], vu0_float_x(-rand_range(0.0f, 1.0f))));
        side = rand_range(-1.0f, 1.0f);
        up = rand_range(-1.0f, 1.0f);
        velocity = aimed(side, up);
        turn(&velocity, moby->basis);
        velocity = vu0_resize_at(&velocity, rand_range(1.0f / 30.0f, 1.0f / 15.0f));
        life = rand_int(0xA, 0x1E);
        dir = -1;
        size = rand_range(73500.0f, 147000.0f);
        colour = color_mix(0x102080, 0x204080, rand_range(0.0f, 1.0f));
        if (rand_below(2)) {
            dir = 1;
        }
        particle_type_61_spawn(&position, &velocity, life, colour, dir, 0x80, 0, size, size * 0.6f, 0.0f, D_00221CB8[rand_below(4)]);
    }
    explosion_spawn(start, 0, 0, 0, 0, 0, 0, 0, 0.2f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 1, 0, 0x80800, 0,
                  0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&D_00222B50);
}
