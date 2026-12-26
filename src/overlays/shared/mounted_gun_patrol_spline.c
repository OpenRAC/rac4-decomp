/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad4[0xC];
} Path;

typedef struct {
    u8 pad0[0x160];
    vu0_q heading;
    u8 pad170[0x70];
    Path *path;
    s32 index;
    s32 step;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern s32 path_find_nearest_point(vu0_q, Path *, s32);

/* The square of a vector's length on the ground. */
static __inline__ f32 length_squared_xy(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Follows a path back and forth: takes the nearest point first, then the next one when close, and heads for it. */
void mounted_gun_patrol_spline(Moby *moby, Path *path) {
    Vars *vars = moby->vars;

    if (vars->path != path) {
        vars->index = path_find_nearest_point(moby->position, path, 1);
        if ((path->count >> 1) < vars->index) {
            vars->step = -1;
        } else {
            vars->step = 1;
        }
        vars->path = path;
    }
    if (length_squared_xy(vu0_sub_xyz(((vu0_q *)path)[vars->index + 1], moby->position)) < 0.09f) {
        vars->index += vars->step;
        if (vars->index < 0) {
            vars->index = 1;
            vars->step = 1;
        }
        if (vars->index > path->count - 1) {
            vars->index = path->count - 2;
            vars->step = -1;
        }
    }
    vars->heading = vu0_sub_xyz(((vu0_q *)path)[vars->index + 1], moby->position);
    vars->heading = vu0_set_z(vars->heading, vu0_const_x(0));
    vu0_unit_xy(&vars->heading);
}
