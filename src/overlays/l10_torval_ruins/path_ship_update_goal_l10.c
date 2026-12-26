/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_10.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 pad04[0xC];
} Path;

#define POINT(path, i) (*(vu0_q *)((u8 *)(path) + 0x10 + (i) * 16))

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    u8 pad000[0x3FC];
    s32 path;
    u8 pad400[0x30];
    union {
        vu0_q q;
        struct {
            f32 x, y, z, w;
        } f;
    } goal;
    u8 pad440[4];
    s32 direction;
} Vars;

extern Path *level_splines[];
extern f32 segment_get_point_fraction_l10(vu0_q, vu0_q, vu0_q, f32);
extern Moby *path_ship_get_target_l10(Moby *);
extern f32 path_find_nearest_position_l10(Path *, vu0_q);
extern s32 path_get_shorter_direction_l10(Moby *, f32);

/* Squared length of the xyz of a vector. */
static __inline__ f32 length_sq(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The number of the point after i on a closed path. */
static __inline__ s32 next_of(const Path *path, s32 i) {
    return i == path->count - 1 ? 0 : i + 1;
}

/* The number of the point before i. */
static __inline__ s32 previous_of(const Path *path, s32 i) {
    return i == 0 ? path->count - 1 : i - 1;
}

/* Keeps the point the moby heads for on its path: moves on to the next point when near, or back a point. */
void path_ship_update_goal_l10(Moby *moby) {
    Vars *vars = moby->vars;
    Path *path = level_splines[vars->path];
    vu0_q point;
    f32 progress;

    if (path == 0) {
        return;
    }
    {
        s32 i = (s32)vu0_lane_w(vars->goal.q);
        s32 next = next_of(path, i);

        progress = segment_get_point_fraction_l10(POINT(path, i), vu0_sub_xyz(POINT(path, next), POINT(path, i)), moby->position,
                                  vec_w(POINT(path, i)));
        vars->goal.q = vu0_set_w(vars->goal.q, vu0_w_float((f32)i + progress));
    }
    if (path_ship_get_target_l10(moby)) {
        vars->direction = path_get_shorter_direction_l10(moby, path_find_nearest_position_l10(path, path_ship_get_target_l10(moby)->position));
    }
    if (vars->direction > 0) {
        s32 i;

        progress = vu0_load_f(&vars->goal.f.w);
        i = next_of(path, (s32)progress);
        point = POINT(path, i);
        if (length_sq(vu0_sub_xyz(moby->position, point)) <= 9.0f) {
            progress = i;
            point = POINT(path, next_of(path, i));
        }
        vars->goal.q = point;
        vars->goal.q = vu0_set_w(vars->goal.q, vu0_w_float(progress));
    } else {
        s32 i;

        progress = vu0_load_f(&vars->goal.f.w);
        i = (s32)progress;
        if (i >= path->count) {
            i = path->count - 1;
        }
        point = POINT(path, i);
        if (length_sq(vu0_sub_xyz(moby->position, point)) <= 9.0f) {
            i = previous_of(path, i);
            progress = i;
            point = POINT(path, i);
        }
        vars->goal.q = point;
        vars->goal.q = vu0_set_w(vars->goal.q, vu0_w_float(progress));
    }
    {
        vu0_q to_goal = vu0_sub_xyz(vars->goal.q, moby->position);
        vu0_q step;

        vu0_resize_into(step, to_goal, 100.0f);
        vars->goal.q = vu0_set_xy(vars->goal.q, vu0_add_xyz(moby->position, step));
    }
    progress = path_find_nearest_position_l10(path, moby->position);
    vars->goal.q = vu0_set_w(vars->goal.q, vu0_w_float(progress));
}
