/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef union {
    vu0_q v;
    struct {
        f32 x, y, z, w;
    } f;
} Vec;

/* A path: a row with the number of its points, then the points. */
typedef union {
    s32 count;
    vu0_q v;
    struct {
        f32 x, y, z, w;
    } f;
} Path;

typedef struct {
    u8 pad00[0x23];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 f31;
    u8 pad32[2];
    u16 flags;
} PathLightMoby;

typedef struct {
    u8 pad000[0xE0];
    s32 segment;
    f32 along;
    s32 path;
    u8 pad0EC[4];
    f32 velocity[4];
    Vec turn;
    u8 pad110[0x11C - 0x110];
    PathLightMoby *light;
    f32 accel;
    f32 maxSpeed;
    f32 turnAccel;
    f32 turnSpeed;
    f32 speed;
    f32 rollRange;
    f32 rollLimit;
    u8 pad13C[4];
    f32 heading;
    f32 nextHeading;
    f32 pitch;
    f32 nextPitch;
    s32 lastSegment;
    s32 fades;
    s32 stops;
} Vars;

typedef struct {
    u8 pad00[0x10];
    Vec position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 spin[4];
} Moby;

extern Path *level_splines[];
extern s32 path_step_point_by_distance(Path *path, vu0_q *point, s32 *index, f32 *along, f32 step, s32 wrap);
extern f32 math_atan2(f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern f32 angle_lerp(f32, f32, f32);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);

/* The distance of two points on the ground. */
static __inline__ f32 ground_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The direction from one point to another on the ground. */
static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* A number in memory. */
static __inline__ f32 number_at(const f32 *at) {
    return *at;
}

/* The light's strength at a distance from the start of the path. */
static __inline__ f32 fade_in(f32 distance, f32 range) {
    return distance / range * 128.0f;
}

/* The light's strength at a distance from the end of the path. */
static __inline__ f32 fade_out(f32 distance, f32 range) {
    return (1.0f - distance / range) * 128.0f;
}

/* An angle in degrees as radians. */
static __inline__ f32 radians(f32 degrees) {
    return degrees * 0.017453292f;
}

/* A value kept between two limits. */
static __inline__ f32 clamp(f32 value, f32 low, f32 high) {
    value = value > high ? high : value;
    return value < low ? low : value;
}

/* Moves an object along its path: at the end it starts again or stops. It turns, tilts and rolls
 * with the path, and its light fades in at the first point and out at the last. */
void path_mover_advance(Moby *moby) {
    Vars *vars = moby->vars;
    f32 step = vars->speed * (1.0f / 60.0f);
    Path *path = level_splines[vars->path];
    vu0_q target;
    f32 x, y, z;
    f32 ratio;
    f32 yaw, tilt, roll;
    f32 goal;
    vu0_q xy;

    vars->light->flags &= ~2;
    vars->light->flags &= ~1;
    vars->light->f31 = 1;
    if (path_step_point_by_distance(path, &target, &vars->segment, &vars->along, step, 0)) {
        s32 first;

        if (step >= 0.0f) {
            first = 0;
        } else {
            first = path->count - 1;
        }
        vars->segment = first;
        vars->along = 0.0f;
        if (vars->stops == 0) {
            vu0_q *point = step >= vars->along ? &path[1].v : &path[path->count].v;

            moby->position.v = vu0_set_xyz(moby->position.v, *point);
        }
        return;
    }
    if (vars->segment != vars->lastSegment) {
        s32 next, after;

        vars->lastSegment = vars->segment;
        next = (vars->segment + 1) % path->count;
        after = (next + 1) % path->count;
        if (ground_distance(path[next + 1].v, path[after + 1].v) < 0.0001f) {
            after = (next + 2) % path->count;
        }
        vars->heading = heading(path[next + 1].v, path[vars->segment + 1].v);
        vars->nextHeading = heading(path[after + 1].v, path[next + 1].v);
        vars->pitch = -math_atan2(ground_distance(path[vars->segment + 1].v, path[next + 1].v), vu0_lane_z(path[next + 1].v) - vu0_lane_z(path[vars->segment + 1].v));
        vars->nextPitch = -math_atan2(ground_distance(path[next + 1].v, path[after + 1].v), vu0_lane_z(path[after + 1].v) - vu0_lane_z(path[next + 1].v));
    }
    if (vars->fades) {
        s32 alpha;

        if (ground_distance(moby->position.v, path[1].v) < 30.0f) {
            alpha = fade_in(ground_distance(moby->position.v, path[1].v), 30.0f);
        } else if (ground_distance(moby->position.v, path[path->count].v) < 30.0f) {
            alpha = fade_out(ground_distance(moby->position.v, path[path->count].v), 30.0f);
        } else {
            alpha = 0x80;
        }
        alpha = alpha < 0x81 ? alpha : 0x80;
        alpha = alpha > -1 ? alpha : 0;
        vars->light->alpha = alpha;
    }
    x = vec_x(moby->position.v);
    y = vec_y(moby->position.v);
    z = vec_z(moby->position.v);
    game_spring(&x, &vars->velocity[0], vu0_lane_x(target), number_at(&vars->accel), number_at(&vars->maxSpeed), 0.0f);
    game_spring(&y, &vars->velocity[1], vu0_lane_y(target), number_at(&vars->accel), number_at(&vars->maxSpeed), 0.0f);
    game_spring(&z, &vars->velocity[2], vu0_lane_z(target), number_at(&vars->accel), number_at(&vars->maxSpeed), 0.0f);
    xy = vu0_load_pair(x, y);
    moby->position.v = vu0_set_xyz(moby->position.v, vu0_join(xy, vu0_load_pair(z, 0)));
    ratio = vars->along / vu0_lane_w(path[vars->segment + 1].v);
    goal = angle_lerp(vars->heading, vars->nextHeading, ratio);
    yaw = vu0_lane_z(vars->turn.v);
    angle_spring_step(&moby->spin[2], &yaw, goal, number_at(&vars->turnAccel), number_at(&vars->turnSpeed), 0.0f, 0);
    vars->turn.v = vu0_set_z(vars->turn.v, vu0_load_x(yaw));
    goal = angle_lerp(vars->pitch, vars->nextPitch, ratio);
    tilt = vu0_lane_y(vars->turn.v);
    angle_spring_step(&moby->spin[1], &tilt, goal, number_at(&vars->turnAccel), number_at(&vars->turnSpeed), 0.0f, 0);
    vars->turn.v = vu0_set_y(vars->turn.v, vu0_load_x(tilt));
    goal = -vec_z(vars->turn.v) / radians(vars->rollLimit);
    roll = vec_x(vars->turn.v);
    angle_spring_step(&moby->spin[0], &roll, clamp(goal, -1.0f, 1.0f) * radians(vars->rollRange), 0.003f, number_at(&vars->turnSpeed), 0.0f, 0);
    vars->turn.v = vu0_set_x(vars->turn.v, vu0_load_x(roll));
}
