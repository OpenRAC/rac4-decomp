/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xF8];
    f32 yaw;
} Rider;

typedef struct {
    u8 pad0[0xE0];
    s32 point;
    s32 fE4;
    s32 path_index;
    u8 padEC[4];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    u8 padFC[4];
    vu0_q velocity;
    u8 pad110[0xC];
    Rider *rider;
    u8 pad120[0x1C];
    s32 start_point;
    f32 next_yaw;
    f32 second_yaw;
    f32 next_pitch;
    f32 second_pitch;
    s32 f150;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
    u8 padB0[0x48];
    f32 yaw;
} Moby;

extern vu0_q *level_splines[];
extern f32 math_atan2(f32, f32);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    v = vu0_square(v);
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(v, vu0_ones()), saved));
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

static __inline__ f32 heading(vu0_q from, vu0_q to) {
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

static __inline__ vu0_q away(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Keeps the length of a stretch in the fourth lane of its first point. */
static __inline__ void set_size(vu0_q *v, f32 size) {
    *v = vu0_set_w(*v, vu0_w_float(size));
}

/* Puts an object at its start on its path: works out the length of every stretch, the turn and the slope of the next
 * two, and sets it down there at rest, looking along the path. */
void path_mover_place_at_start(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q *path = level_splines[vars->path_index];
    s32 i, next, after;

    for (i = 0; i < *(s32 *)path - 1; i++) {
        set_size(&path[i + 1], length(away(path[i + 2], path[i + 1])));
    }
    set_size(&path[i + 1], length(away(path[1], path[i + 1])));
    vars->fE4 = 0;
    vars->f150 = vars->start_point;
    vars->point = vars->start_point;
    next = (vars->point + 1) % *(s32 *)path;
    after = (next + 1) % *(s32 *)path;
    vars->next_yaw = heading(path[vars->point + 1], path[next + 1]);
    vars->second_yaw = heading(path[next + 1], path[after + 1]);
    vars->next_pitch = math_atan2(length_xy(vu0_sub_xyz(path[vars->point + 1], path[next + 1])), vu0_lane_z(path[next + 1]) - vu0_lane_z(path[vars->point + 1]));
    vars->second_pitch = math_atan2(length_xy(vu0_sub_xyz(path[next + 1], path[after + 1])), vu0_lane_z(path[after + 1]) - vu0_lane_z(path[next + 1]));
    moby->position = path[vars->point + 1];
    moby->yaw = heading(path[vars->point + 1], path[next + 1]);
    vars->rider->yaw = moby->yaw;
    vars->velocity = vu0_set_xyz(vars->velocity, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0)));
    vars->fF0 = vars->fF4 = vars->fF8 = 0.0f;
}
