/* cflags: @divpad -mvu0-use-vf0-vf6 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_10.h"
#include "names/levels.h"

/* An object: its position, its size and its axes. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x50];
    f32 size;
    u8 pad74[0x4C];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 x, y, z;
} Point;

/* The two places on the object, for a size of 1. */
extern Point short_fuse_barrel_puff_offsets[2];

/* A random number below n. */
extern s32 rand_below(s32);

/* Draws a bolt of lightning from a point in a direction. */
extern void lightning_arc_draw_short_sparks_l10(Moby *moby, vu0_q from, vu0_q to, f32 length, f32 spread_x,
                              f32 spread_y, f32 spread_z, f32 variance, f32 size, s32 flash_from, s32 flash_to);

/* Two pairs of words as a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A place on the object in the world. */
#define PLACE(moby, point, m, acc)                                                                              \
    vu0_add_xyz(vu0_turn_xyz_acc(vu0_scale_xyz(join(vu0_load_xy((point).x, (point).y), vu0_load_z((point).z)), \
                                               vu0_load_x((moby)->size)),                                       \
                                 m, acc),                                                                       \
                (moby)->position)

/* The quaternion of a turn about a unit axis, before its scale by the root of 2. */
static __inline__ vu0_q axis_turn(vu0_q axis, f32 half) {
    s32 word;
    vu0_q lanes = vu0_from_quad(vu0_c60_apart(half, word));

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* Makes the quaternion of a turn about an axis of any length. The compiler keeps the address of the unit axis in a
 * register for the normalize. */
#define SET_TURN(quat, axis, half, acc)                                                   \
    {                                                                                     \
        vu0_q unit;                                                                       \
        vu0_q *to = &unit;                                                                \
                                                                                          \
        *to = axis;                                                                       \
        vu0_normalize_sum(to, vu0_sum_acc(vu0_mul(*to, *to), vu0_ones(), acc));           \
        *quat = axis_turn(unit, half);                                                    \
    }

/* Turns a direction about an axis, by twice the angle half. */
#define SET_AIM(out, direction, axis, half, acc)                                          \
    {                                                                                     \
        vu0_q quat;                                                                       \
        vu0_q side = direction, front = axis;                                             \
        vu0_q *aim = out;                                                                 \
        vu0_q *turn = &quat;                                                              \
                                                                                          \
        SET_TURN(turn, front, half, acc)                                                  \
        *aim = vu0_spin_back(side, vu0_scale(quat, vu0_root2_x()));                       \
    }

/* One time in seven each, draws a bolt of lightning out of the two ends of an object, across it and turned about its
 * first axis. */
void explosive_barrel_emit_end_sparks_l10(Moby *moby) {
    if (rand_below(7) == 0) {
        const vu0_q *m = moby->basis;
        vu0_q dir;
        vu0_q position;
        s32 acc;

        position = PLACE(moby, short_fuse_barrel_puff_offsets[0], m, acc);
        SET_AIM(&dir, m[2], m[0], 0.31410927f, acc)
        lightning_arc_draw_short_sparks_l10(moby, position, dir, moby->size * 46.0f, 0.1f, 0.1f, 0.1f, 0.1f, 0.5f, 1, 1);
    }
    if (rand_below(7) == 0) {
        const vu0_q *m = moby->basis;
        vu0_q dir;
        vu0_q position;
        s32 acc;

        position = PLACE(moby, short_fuse_barrel_puff_offsets[1], m, acc);
        SET_AIM(&dir, m[2], m[0], 1.7276009f, acc)
        lightning_arc_draw_short_sparks_l10(moby, position, dir, moby->size * 42.0f, 0.0f, 0.15f, 0.1f, 0.0f, 0.5f, 1, 1);
    }
}
