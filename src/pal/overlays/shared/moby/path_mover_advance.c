/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x23];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u8 pad32[2];
    u16 flags;
} Rider;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    f32 fE4;
    s32 fE8;
    u8 padEC[4];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    u8 padFC[4];
    vu0_q f100;
    u8 pad110[0xC];
    Rider *f11C;
    f32 f120;
    f32 f124;
    f32 f128;
    f32 f12C;
    f32 f130;
    f32 f134;
    f32 f138;
    s32 f13C;
    f32 f140;
    f32 f144;
    f32 f148;
    f32 f14C;
    s32 f150;
    s32 f154;
    s32 f158;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
    u8 padB0[0x40];
    f32 fF0;
    f32 pitch;
    f32 yaw;
} Moby;

extern vu0_q *level_splines[];
extern f32 math_atan2_pal(f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern s32 path_step_point_by_distance(vu0_q *, vu0_q *, s32 *, f32 *, s32, f32);
extern f32 angle_lerp(f32, f32, f32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* The length of a vector on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The direction from one point to another on the ground plane. */
static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* How visible something is at a distance from where it appears. */
static __inline__ s32 fade_in(f32 distance, f32 range) {
    return distance / range * 128.0f;
}

/* The same for a path's end; the value is taken from full view. */
static __inline__ s32 fade_out(f32 distance, f32 range) {
    return (1.0f - distance / range) * 128.0f;
}

/* A part, kept between -1 and 1, of the most there can be. */
static __inline__ f32 share(f32 part, f32 most) {
    part = MIN(part, 1.0f);
    part = MAX(part, -1.0f);
    return part * most;
}

/* The point a run along the path starts from, by the direction of travel. */
static __inline__ s32 first_of(f32 step, vu0_q *path) {
    if (step >= 0.0f) {
        return 0;
    }
    return *(s32 *)path - 1;
}

/* One of the numbers that tune the object's motion. */
static __inline__ f32 setting(const f32 *p) {
    return *p;
}

/* Moves an object along its closed path by one step: at the end it starts again from the other side; on a new stretch the
 * turn and the slope of this stretch and the next are worked out; near both ends the rider fades.
 * Position and angles follow their goals with a pull and a damping, and the object leans into its turns. */
void path_mover_advance(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q *path = level_splines[vars->fE8];
    f32 step = vars->f130 * 0.020000001f;
    vu0_q point, xy;
    f32 x, y, z, yaw, pitch, roll;
    f32 part, goal;

    vars->f11C->flags &= ~2;
    vars->f11C->flags &= ~1;
    vars->f11C->f31 = 1;
    if (path_step_point_by_distance(path, &point, &vars->fE0, &vars->fE4, 0, step)) {
        vu0_q *place;

        vars->fE0 = first_of(step, path);
        vars->fE4 = 0.0f;
        if (vars->f158 != 0) {
            return;
        }
        place = step >= 0.0f ? &path[1] : &path[*(s32 *)path];
        moby->position = vu0_set_xyz(moby->position, *place);
        return;
    }
    if (vars->fE0 != vars->f150) {
        s32 next, after;

        vars->f150 = vars->fE0;
        next = (vars->fE0 + 1) % *(s32 *)path;
        after = (next + 1) % *(s32 *)path;
        if (length_xy(vu0_sub_xyz(path[next + 1], path[after + 1])) < 0.0001f) {
            after = (next + 2) % *(s32 *)path;
        }
        vars->f140 = heading(path[vars->fE0 + 1], path[next + 1]);
        vars->f144 = heading(path[next + 1], path[after + 1]);
        vars->f148 = -math_atan2_pal(length_xy(vu0_sub_xyz(path[vars->fE0 + 1], path[next + 1])), vu0_lane_z(path[next + 1]) - vu0_lane_z(path[vars->fE0 + 1]));
        vars->f14C = -math_atan2_pal(length_xy(vu0_sub_xyz(path[next + 1], path[after + 1])), vu0_lane_z(path[after + 1]) - vu0_lane_z(path[next + 1]));
    }
    if (vars->f154 != 0) {
        s32 alpha;

        if (length_xy(vu0_sub_xyz(moby->position, path[1])) < 30.0f) {
            alpha = fade_in(length_xy(vu0_sub_xyz(moby->position, path[1])), 30.0f);
        } else if (length_xy(vu0_sub_xyz(moby->position, path[*(s32 *)path])) < 30.0f) {
            alpha = fade_out(length_xy(vu0_sub_xyz(moby->position, path[*(s32 *)path])), 30.0f);
        } else {
            alpha = 128;
        }
        alpha = MIN(alpha, 128);
        alpha = MAX(alpha, 0);
        vars->f11C->alpha = alpha;
    }
    x = vec_x(moby->position);
    y = vec_y(moby->position);
    z = vec_z(moby->position);
    game_spring(&x, &vars->fF0, vu0_lane_x(point), setting(&vars->f120), setting(&vars->f124), 0.0f);
    game_spring(&y, &vars->fF4, vu0_lane_y(point), setting(&vars->f120), setting(&vars->f124), 0.0f);
    game_spring(&z, &vars->fF8, vu0_lane_z(point), setting(&vars->f120), setting(&vars->f124), 0.0f);
    xy = vu0_load_pair(x, y);
    moby->position = vu0_set_xyz(moby->position, vu0_join(xy, vu0_load_pair(z, 0)));
    part = vars->fE4 / vu0_lane_w(path[vars->fE0 + 1]);
    goal = angle_lerp(vars->f140, vars->f144, part);
    yaw = vu0_lane_z(vars->f100);
    angle_spring_step(&moby->yaw, &yaw, goal, setting(&vars->f128), setting(&vars->f12C), 0.0f, 0);
    vars->f100 = vu0_set_z(vars->f100, vu0_load_x(yaw));
    goal = angle_lerp(vars->f148, vars->f14C, part);
    pitch = vu0_lane_y(vars->f100);
    angle_spring_step(&moby->pitch, &pitch, goal, setting(&vars->f128), setting(&vars->f12C), 0.0f, 0);
    vars->f100 = vu0_set_y(vars->f100, vu0_load_x(pitch));
    goal = -vec_z(vars->f100) / (vars->f138 * 0.017453292f);
    goal = share(goal, vars->f134 * 0.017453292f);
    roll = vec_x(vars->f100);
    angle_spring_step(&moby->fF0, &roll, goal, 0.003f, setting(&vars->f12C), 0.0f, 0);
    vars->f100 = vu0_set_x(vars->f100, vu0_load_x(roll));
}
