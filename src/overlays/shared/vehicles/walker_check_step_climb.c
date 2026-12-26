/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* The functions of a kind of object; the one here returns its velocity. */
typedef struct {
    u8 pad0[0x40];
    vu0_q *(*f40)(void *);
} Actions;

/* A walker: f38 to f41 its climb, fC8 the ground under each foot, f270 the places of the feet, f2B0 which of them stand,
 * f2B4 how far they reach, f2C4 what they hold. */
typedef struct {
    u8 pad00[0x38];
    u8 f38;
    s8 f39;
    u8 pad3A[0x41 - 0x3A];
    u8 climb_frames;
    u8 pad42[0x4C - 0x42];
    Actions *f4C;
    u8 pad50[0xC8 - 0x50];
    s16 fC8[4];
    u8 padD0[0x270 - 0xD0];
    vu0_q f270[4];
    u8 f2B0[4];
    f32 foot_heights[4];
    s8 f2C4[4];
} WalkerLegsVars;

/* The object that walks. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    void *fB8;
    u8 padBC[4];
    vu0_q basis[3];
} Owner;

/* The two legs of each side. */
extern s32 walker_step_leg_pairs[4][2];

/* The direction of each side. */
extern vu0_q D_003ABAD0[];
vu0_q *walker_step_probe_directions_ptr = D_003ABAD0;

/* Whether a kind of ground can be climbed from. */
extern s32 walker_surface_is_safe(s32);

/* Moves a sphere from one point to another; returns the part of the way that is free. */
extern f32 collision_sweep_sphere(f32, vu0_q, vu0_q, s32, void *);

/* Starts a climb of a height. */
extern void walker_jump(Owner *, WalkerLegsVars *, f32);

/* How far a sphere gets from one point to another. */
static __inline__ f32 trace(vu0_q from, vu0_q to, s32 flags) {
    return collision_sweep_sphere(1.5f, from, to, flags, 0);
}

/* Part of a time that is over. */
static __inline__ f32 part_of(s32 now, f32 all) {
    return now / all;
}

/* A value kept between two limits. */
static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    v = v > high ? high : v;
    return v < low ? low : v;
}

/* The place of a mover's foot. */
static __inline__ vu0_q foot_place(const WalkerLegsVars *mover, s32 leg) {
    return *(const vu0_q *)((const u8 *)mover + leg * 16 + 0x270);
}

/* A point a little above another one, along the third axis of basis. */
static __inline__ void put_above(vu0_q *out, const vu0_q *point, const vu0_q *basis) {
    *out = vu0_add_xyz(*point, vu0_scale_xyz(basis[2], vu0_const_x(0x3F59999A)));
}

/* A point moved to a height. */
static __inline__ void put_at_height(vu0_q *out, const vu0_q *v, f32 height) {
    *out = vu0_set_z(*v, vu0_float_x(height));
}

/* Direction i in the mover's frame, made level and of length 1. */
static __inline__ void side_way(vu0_q *way, s32 i, const vu0_q *basis) {
    *way = vu0_turn(walker_step_probe_directions_ptr[i], basis);
    *way = vu0_set_z(*way, vu0_const_x(0));
    vu0_normalize(way);
}

/* Looks for a side on which both legs stand higher than the legs across: a step to climb. Starts the climb where the way
 * up is free, else pushes the mover away from the last side that was blocked. */
void walker_check_step_climb(Owner *owner, WalkerLegsVars *mover) {
    vu0_q way;
    vu0_q *velocity = mover->f4C->f40(owner->fB8);
    s32 blocked;
    s32 i, j;

    if (owner->state != 3 || vu0_lane_z(*velocity) < 0.016666668f) {
        blocked = -1;
        for (i = 0; i < 4; i++) {
            f32 sum = 0.0f, ground = 0.0f, high = 0.0f, low = 1024.0f, across;
            s32 other, leg;
            vu0_q from, to, middle, outer, start;

            for (j = 0; j < 2 && mover->f2B0[leg = walker_step_leg_pairs[i][j]] && walker_surface_is_safe(mover->fC8[leg]); j++) {
                ground += vu0_lane_z(foot_place(mover, leg));
                sum += mover->foot_heights[leg];
                low = low > mover->foot_heights[leg] ? mover->foot_heights[leg] : low;
                high = high < mover->foot_heights[leg] ? mover->foot_heights[leg] : high;
            }
            if (j != 2) {
                continue;
            }
            if (high - low > 2.0f) {
                continue;
            }
            ground = vu0_lane_z(owner->position) - ground * 0.5f;
            if (ground > 1.0f) {
                continue;
            }
            other = (i + 2) % 4;
            sum *= 0.5f;
            across = 0.0f;
            for (j = 0; j < 2 && !mover->f2B0[leg = walker_step_leg_pairs[other][j]] && mover->f2C4[leg] < 0; j++) {
                across += mover->foot_heights[leg];
            }
            if (j < 2) {
                continue;
            }
            across *= 0.5f;
            if (sum - across < 3.5f) {
                continue;
            }
            side_way(&way, i, owner->basis);
            put_above(&from, &owner->position, owner->basis);
            put_at_height(&to, &from, sum + 2.0f);
            to = vu0_to_quad(to);
            if (trace(from, to, 0x10006) < 1.0f) {
                blocked = i;
                continue;
            }
            middle = 0;
            for (j = 0; j < 2; j++) {
                leg = walker_step_leg_pairs[i][j];
                middle = vu0_add_xyz(middle, foot_place(mover, leg));
            }
            outer = vu0_scale_xyz(middle, vu0_const_x(0x3F000000));
            outer = vu0_add_xyz(outer, vu0_scale_xyz(way, vu0_const_x(0x40800000)));
            middle = vu0_from_quad(to);
            outer = vu0_copy_z(outer, middle);
            start = outer;
            if (trace(middle, outer, 0x10006) < 1.0f) {
                blocked = i;
                continue;
            }
            outer = vu0_set_z(outer, vu0_float_x(sum - 2.5f));
            if (trace(start, outer, 6) == 1.0f) {
                blocked = i;
                continue;
            }
            mover->f38 = 1;
            *velocity = vu0_scale_xyz(way, vu0_const_x(0x3E4CCCCE));
            walker_jump(owner, mover, sum + 2.0f - ((f32 *)&owner->position)[2]);
            mover->f39 = i;
            break;
        }
        if (blocked >= 0) {
            f32 part;

            if (mover->climb_frames < 30) {
                mover->climb_frames++;
            }
            side_way(&way, blocked, owner->basis);
            part = clamp(part_of(mover->climb_frames, 30.0f), 0.0f, 1.0f);
            way = vu0_scale_xyz(way, vu0_float_x(-(part * 0.10833334f)));
            *velocity = vu0_set_xy(*velocity, vu0_lerp_xy(*velocity, way, vu0_float_x(part * part * 0.8f)));
        } else {
            mover->climb_frames = 0;
        }
    } else {
        mover->climb_frames = 0;
    }
}
