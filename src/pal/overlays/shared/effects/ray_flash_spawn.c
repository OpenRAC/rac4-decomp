/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL counterpart of func_L01_00431CC8. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Class {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct Vars {
    s32 f0;
    s16 f4;
    u8 pad6[2];
    s8 f8;
    s8 f9;
} Vars;

typedef struct Moby Moby;

struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32;
    u8 pad34[0x3C];
    f32 scale;
    u8 pad74[0x38];
    Vars *pvars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
    vu0_q fF0;
};

Moby *moby_spawn_pal(s32, s32);
void func_L01_00591BD8(Moby *, s32, s32);
void matrix_get_euler_angles_pal(vu0_q *, vu0_q *);

/* Stores a vector. */
static __inline__ void put(vu0_q *to, vu0_q v) {
    *to = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    put(&r, v);
    vu0_normalize(&r);
    return r;
}

/* A cross product, written over the second vector. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The first row of a matrix: a unit vector. */
static __inline__ void set_front(vu0_q *row, vu0_q v) {
    *row = unit_of(v);
}

/* The second row, square to the first and to a rough up vector. */
static __inline__ void set_side(vu0_q *m, vu0_q front, vu0_q up) {
    m[1] = cross(front, unit_of(up));
}

/* The third row, square to the other two. */
static __inline__ void set_top(vu0_q *row, vu0_q side, vu0_q front) {
    *row = cross(side, front);
}

/* Sets a byte of the flash from a whole number. */
static __inline__ void set_f8(Vars *vars, s32 value) {
    vars->f8 = value;
}

/* The size of an object against that of its class; 1 for a dead one. */
static __inline__ f32 size_of(Moby *moby) {
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
        return moby->scale / moby->class_data->scale;
    }
    return 1.0f;
}

/* Copies three rows. */
static __inline__ void copy_rows(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Makes a muzzle flash that points along a direction, without an owner. */
Moby *ray_flash_spawn(s32 unused, vu0_q dir, vu0_q up, s32 kind, f32 scale) {
    vu0_q matrix[4];
    Moby *moby = moby_spawn_pal(0x200F, 0x10);
    Vars *vars;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return 0;
    }
    vars = moby->pvars;
    moby->f30 = 0xFF;
    moby->f32 = 0xFF;
    moby->parent = 0;
    set_f8(vars, -1);
    moby->scale = scale * size_of(moby->parent) * 0.4f;
    vars->f0 = kind;
    func_L01_00591BD8(moby, 0, -1);
    vars->f4 = 0x25;
    vars->f9 = -1;
    set_front(&matrix[0], dir);
    set_side(matrix, matrix[0], up);
    set_top(&matrix[2], matrix[1], matrix[0]);
    matrix_get_euler_angles_pal(matrix, &moby->fF0);
    copy_rows(moby->basis, matrix);
    return moby;
}
