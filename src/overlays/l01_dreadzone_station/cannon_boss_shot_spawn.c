/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0_acc.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q origin;
    vu0_q direction;
    s32 f20;
    f32 speed;
    f32 distance;
    s32 f2C;
} ShotVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    u8 f30;
    u8 f31;
    s16 f32_;
    u8 pad34[4];
    s64 light_word;
    u8 pad40[0xAC - 0x40];
    ShotVars *pvars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
    f32 rotation[4];
} Moby;

extern vu0_q level_up_vector[];
extern Moby *moby_spawn(s32, s32);
extern void matrix_get_euler_angles(vu0_q *, f32 *);

/* The length of a vector, in x. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_square(v);

    return vu0_sqrt_into(vu0_sum_xyz_held(squares, vu0_ones()), saved, squares);
}

/* A direction scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize_sum(&v, vu0_sum_xyz_over(vu0_mul(v, v), vu0_ones()));
    return v;
}

/* A row of a basis scaled to length 1. */
static __inline__ vu0_q unit_row(vu0_q row) {
    vu0_normalize_sum(&row, vu0_sum_xyz_held(vu0_mul(row, row), vu0_ones()));
    return row;
}

/* Squares a basis: x from up and x, y scaled to length 1. */
static __inline__ void square_xy(vu0_q *basis, vu0_q up) {
    vu0_cross_held(up, basis[0]);
    unit_row(basis[1]);
}

/* Squares a basis: z from x and y. */
static __inline__ void square_z(vu0_q *basis) {
    vu0_cross_held(basis[0], basis[1]);
}

/*
 * Spawns a shot of class 0x1C6B at a place, owned by moby, with its direction, distance and speed. The basis built from the direction is
 * never stored: the vectors of the last three steps are thrown away, and the angles are read from the basis the shot was spawned with.
 * do { } while (0): without it the pointer to the variables gets $v0 and the flags $v1.
 */
Moby *cannon_boss_shot_spawn(Moby *moby, s32 arg1, vu0_q place, vu0_q direction, f32 arg4, f32 speed) {
    Moby *shot = moby_spawn(0x1C6B, 0x40);

    if (shot != 0) {
        do {
            ShotVars *vars = shot->pvars;

            shot->f30 = 0xFF;
            shot->f32_ = 0xFF;
            shot->f31 = 1;
            shot->parent = moby;
            shot->light_word = moby->light_word;
            shot->position = place;
            vars->origin = place;
            vars->direction = direction;
            vu0_store_x(&vars->distance, length_of(direction));
            vars->f20 = arg1;
            vars->speed = speed;
            vars->f2C = 0;
            unit_of(direction);
            square_xy(shot->basis, level_up_vector[0]);
            square_z(shot->basis);
            matrix_get_euler_angles(shot->basis, shot->rotation);
        } while (0);
    }
    return shot;
}
