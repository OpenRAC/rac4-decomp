/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad000[4];
    s32 flags;
    u8 pad008[0x30 - 8];
    u8 flat;
    u8 pad031[0x90 - 0x31];
    f32 f90;
    u8 pad094[0x10A - 0x94];
    u8 current;
    u8 last;
    Path *path;
} PathMover;

extern PathMover *moby_get_motion_vars(Moby *);
extern void ui_player_set_lock_owner_default_mp_menu(Moby *, vu0_q, f32, f32);
extern void moby_mover_fly_to(Moby *, vu0_q, f32, f32);
extern s32 moby_motion_set_path(Moby *, Path *, s32, s32);

#define POINT(p, i) (((vu0_q *)(p))[(i) + 1])

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* The dot product of two vectors on the ground. */
static __inline__ f32 dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(a, b));
    return vu0_read_x(saved[0]);
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* The distance between two points on the ground. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Moves an object along a path, forwards or back to its last point, and steps to the next point when it has passed
 * the plane through the current one. Returns 4 when it has arrived there and its flag is set, else 0. */
s32 moby_follow_path(Moby *moby, Path *path, f32 speed, f32 turn) {
    vu0_q way, from, to, step, goal, point;
    PathMover *mover;
    s32 end;
    f32 limit, left, reach, passed;

    mover = moby_get_motion_vars(moby);
    if (mover == 0) {
        return 0;
    }
    if (path != mover->path) {
        moby_motion_set_path(moby, path, -1, 0);
    }
    if (mover->current == mover->last) {
        vu0_q last = POINT(path, mover->last);

        if (!mover->flat) {
            moby_mover_fly_to(moby, last, speed, turn);
        } else {
            ui_player_set_lock_owner_default_mp_menu(moby, last, speed, turn);
        }
        return mover->flags & 4;
    }
    end = 0;
    if (mover->last < mover->current) {
        if (mover->current < path->count - 1) {
            from = POINT(path, mover->current + 1);
            way = vu0_sub_xyz(POINT(path, mover->current), from);
        } else {
            way = vu0_sub_xyz(POINT(path, mover->current), moby->position);
            end = 1;
        }
    } else {
        if (mover->current != 0) {
            from = POINT(path, mover->current - 1);
            way = vu0_sub_xyz(POINT(path, mover->current), from);
        } else {
            way = vu0_sub_xyz(POINT(path, mover->current), moby->position);
            end = 1;
        }
    }
    if (!mover->flat) {
        vu0_normalize(&way);
        limit = dot(way, POINT(path, mover->current)) - mover->f90;
        left = distance(moby->position, POINT(path, mover->last));
    } else {
        way = vu0_set_z(way, vu0_const_x(0));
        vu0_unit_xy(&way);
        limit = dot_xy(way, POINT(path, mover->current)) - mover->f90;
        left = distance_xy(moby->position, POINT(path, mover->last));
    }
    reach = mover->f90 * 10.0f + 1.0f;
    if (!end) {
        reach = fmin_asm(reach, left);
    }
    step = vu0_sub_xyz(POINT(path, mover->current), moby->position);
    if (mover->flat) {
        step = vu0_set_z(step, vu0_const_x(0));
    }
    step = vu0_resize_at(&step, reach);
    goal = vu0_add_xyz(moby->position, step);
    point = goal;
    if (!mover->flat) {
        moby_mover_fly_to(moby, goal, speed, turn);
    } else {
        __asm__("" : "=j"(point) : "0"(point) : "vf2"); /* FAKEMATCH: no instruction; hides that point equals goal, else cse1 passes goal here and drops the copy, and keeps point off $vf2. */
        __asm__(""); /* FAKEMATCH: an empty barrier; without it sched2 puts the first float argument in front of point. */
        ui_player_set_lock_owner_default_mp_menu(moby, point, speed, turn);
    }
    if (!mover->flat) {
        passed = dot(way, moby->position);
    } else {
        passed = dot_xy(way, moby->position);
    }
    if (limit <= passed) {
        mover->current = mover->last < mover->current ? mover->current - 1 : mover->current + 1;
    }
    return 0;
}
