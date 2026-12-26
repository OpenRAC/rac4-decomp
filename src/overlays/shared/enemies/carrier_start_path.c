/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* A path: how many points it has, and from points[1] on the points; w is the distance to the next one. */
typedef union {
    s32 count;
    vu0_q points[1];
} Path;

/* A place in the level. */
typedef struct {
    vu0_q front;
    u8 pad10[0x20];
    vu0_q position;
    u8 pad40[0x40];
} Spot;

/* What the object keeps for itself. */
typedef struct {
    u8 pad000[0x134];
    s32 first_path;
    s32 spot;
    s32 next_path;
    f32 first_speed;
    f32 next_speed;
    u8 pad148[0x20];
    u8 closed;
    u8 pad169[0x1F];
    s32 runs;
    u8 pad18C[0x24];
    s32 path;
    f32 along;
    u8 pad1B8[4];
    f32 speed;
    u8 pad1C0[0x16];
    u8 stays;
    u8 pad1D7[0xB89];
    vu0_q goal;
    u8 padD70[0x30];
    vu0_q points[3];
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q front;
} Moby;

extern Path *level_splines[];
extern Spot *level_cuboids;

extern void moby_set_state(void *, s32, s32);
extern void carrier_play_stop_sound(Moby *, Vars *);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(d, d), vu0_ones()), saved));
}

/* Writes the distance to the next point into a point's w. */
static __inline__ void set_length(vu0_q *point, f32 length) {
    *point = vu0_set_w(*point, vu0_w_float(length));
}

/* Lets the object fly away: a goal far in front of it and below. */
static __inline__ void leave(Moby *moby, Vars *vars) {
    if (vars->stays == 0) {
        vars->goal = vu0_add_xyz(moby->position, vu0_set_z(vu0_scale_xyz(moby->front, vu0_const_x(0x42C80000)), vu0_const_x(0xC1F00000)));
    }
    moby_set_state(moby, 4, -1);
}

/* Puts the object on its next path: takes the path and the speed, and sets up the first three points of the curve it
 * follows, each with the distance to the next one in w. */
void carrier_start_path(Moby *moby, Vars *vars) {
    Path *path;
    s32 again;

    carrier_play_stop_sound(moby, vars);
    again = vars->runs > 0;
    if (again) {
        if (vars->next_path == -1) {
            leave(moby, vars);
            return;
        }
        vars->path = vars->next_path;
        vars->speed = vars->next_speed;
    } else {
        vars->runs++;
        vars->path = vars->first_path;
        vars->speed = vars->first_speed;
    }
    path = level_splines[vars->path];
    if (distance(moby->position, path->points[1]) < 0.001f) {
        vars->along = 0.0f;
        vars->points[0] = path->points[1];
        vars->points[0] = vu0_set_w(vars->points[0], vu0_w_const(0xBF80));
    } else {
        vars->along = -1.0f;
        vars->points[0] = moby->position;
        set_length(&vars->points[0], distance(moby->position, path->points[1]));
    }
    if (again) {
        leave(moby, vars);
        if (vars->closed != 0) {
            set_length(path->points + path->count, distance(path->points[1], *(path->points + path->count)));
            vars->points[1] = path->points[1];
            vars->points[1] = vu0_set_w(vars->points[1], vu0_w_float_plain(((f32 *)&path->points[1])[3]));
            vars->points[2] = path->points[2];
            vars->points[2] = vu0_set_w(vars->points[2], vu0_w_float_plain(((f32 *)&path->points[2])[3]));
        } else {
            vu0_q step = vu0_sub_xyz(*(path->points + path->count), *(path->points + path->count - 1));
            vu0_q short_way, saved[2];

            step = vu0_resize_open_in(step, 0.1f, saved);
            short_way = vu0_w_bits(0x3DCCCCCD);
            *(path->points + path->count) = vu0_set_w(*(path->points + path->count), short_way);
            vars->points[1] = vu0_add_xyz(*(path->points + path->count), step);
            vars->points[1] = vu0_set_w(vars->points[1], short_way);
            vars->points[2] = vu0_add_xyz(vars->points[1], step);
            vars->points[2] = vu0_set_w(vars->points[2], short_way);
        }
    } else {
        Spot *spot;

        moby_set_state(moby, 2, -1);
        spot = &level_cuboids[vars->spot];
        vars->points[1] = spot->position;
        set_length(path->points + path->count, distance(spot->position, *(path->points + path->count)));
        vars->points[2] = vu0_resize_copy(spot->front, 10.0f);
        vars->points[2] = vu0_add_xyz(vars->points[2], spot->position);
        set_length(&vars->points[1], distance(vars->points[2], spot->position));
        vars->points[2] = vu0_set_w(vars->points[2], vu0_w_const(0x40A0));
    }
}
