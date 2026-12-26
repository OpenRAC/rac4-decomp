/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Target;

typedef struct {
    u8 pad0[0xB8];
    Target *target;
} Moby;

typedef struct {
    u8 pad0[0xC];
    s32 extra_count;
    u8 pad10[8];
    f32 radius;
    f32 height;
    s32 own_bone_count;
    u8 pad24[4];
    f32 own_radius;
    f32 own_height;
    u8 pad30[8];
    Target *targets[6];
    s32 used[4];
    f32 radii[2];
    f32 heights[2];
} Vars;

typedef struct {
    f32 start_x;
    f32 y0;
    f32 z0;
    f32 radius;
    f32 end_x;
    f32 y1;
    f32 z1;
    f32 kind;
} BoneCapsule;

extern s32 moby_collect_volumes(Target *, s32);
extern s32 moby_array;
extern s32 game_frame_count;

/* Returns the greater of two numbers. */
static __inline__ f32 fmax2(f32 a, f32 b) { return b > a ? b : a; }

/* The squared distance between two points in the plane. */
static __inline__ f32 flat_square(vu0_q point, vu0_q center, vu0_q *saved) {
    vu0_q offset = vu0_sub_xyz(point, center);

    *saved = vu0_sum_xy(vu0_mul(offset, offset));
    return vu0_read_x(*saved);
}

/* Measures how far the target's shapes reach from its position, and keeps the largest radius
   and height of the parts. */
void bone_effect_update_bounds(Moby *moby, Vars *vars) {
    vu0_q sum[1];
    vu0_q center;
    Target *target;
    BoneCapsule *shape;
    s32 part;
    s32 count;
    s32 i;
    s32 j;
    f32 max_radius;
    f32 max_height;
    f32 extent;
    f32 reach;

    part = (game_frame_count + (((s32)moby - moby_array) >> 8)) % (vars->extra_count + 2);
    if (part < vars->extra_count) {
        if (vars->used[part] == 0) {
            return;
        }
        target = vars->targets[part];
        if (target == 0) {
            return;
        }
    } else {
        if (part != vars->extra_count || vars->own_bone_count == 0) {
            return;
        }
        target = moby->target;
    }
    count = moby_collect_volumes(target, 0);
    center = moby->target->pos;
    max_radius = 0.010000001f;
    max_height = 0.1f;
    shape = (BoneCapsule *)0x70000000;
    for (i = 0; i < count; i++, shape++) {
        vu0_q at = vu0_from_quad(center);

        if (shape->kind == 0.0f) {
            vu0_q ball;
            f32 radius;
            f32 flat;

            flat = flat_square(*(vu0_q *)shape, at, sum);
            ball = *(vu0_q *)shape;
            radius = vec_w(ball);
            extent = flat + radius * radius;
            reach = fabs_asm(vec_z(ball) - vec_z(at)) + radius;
            max_radius = fmax2(max_radius, extent);
            max_height = fmax2(max_height, reach);
        } else {
            vu0_q ball;
            f32 radius;
            f32 flat;

            flat = flat_square(*(vu0_q *)shape, at, sum);
            ball = *(vu0_q *)shape;
            radius = vec_w(ball);
            extent = flat + radius * radius;
            reach = fabs_asm(vec_z(ball) - vec_z(at)) + radius;
            max_radius = fmax2(max_radius, extent);
            max_height = fmax2(max_height, reach);
            flat = flat_square(((vu0_q *)shape)[1], at, sum);
            radius = vu0_lane_w(*(vu0_q *)shape);
            extent = flat + radius * radius;
            reach = fabs_asm(vu0_lane_z(((vu0_q *)shape)[1]) - vec_z(at)) + radius;
            max_radius = fmax2(max_radius, extent);
            max_height = fmax2(max_height, reach);
        }
    }
    max_radius = sqrt_asm(max_radius);
    if (part < vars->extra_count) {
        vars->radii[part] = max_radius;
        vars->heights[part] = max_height;
    } else {
        vars->own_radius = max_radius;
        vars->own_height = max_height;
    }
    vars->radius = vars->own_radius;
    vars->height = vars->own_height;
    for (j = 0; j < vars->extra_count; j++) {
        vars->radius = fmax2(vars->radius, vars->radii[j]);
        vars->height = fmax2(vars->height, vars->heights[j]);
    }
}
