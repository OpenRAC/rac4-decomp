/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q *(*velocity)(s32);
} Kind;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x98];
    s32 parent;
} Moby;

typedef struct {
    u8 pad000[0x1C];
    s16 surface;
    u8 slide;
    u8 pad01F[0x22];
    u8 f41;
    u8 pad042[0xA];
    Kind *kind;
    u8 pad050[0x78];
    s16 surfaces[4];
    u8 pad0D0[0x1A0];
    vu0_q points[4];
    u8 hit[4];
    u8 pad2B4[0x14C];
    vu0_q normal;
} Vars;

extern f32 math_atan2_pal(f32, f32);
extern s32 surface_is_slippery(s32);
extern s32 vector_xy_any_greater(vu0_q, f32);

/* A value as a part of the whole. */
static __inline__ f32 share(f32 value, f32 whole) {
    return value / whole;
}

/* The square of a vector's length in the ground plane. */
static __inline__ f32 square_xy(vu0_q v) {
    vu0_q sum[1];

    sum[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(sum[0]);
}

/* A vector in the ground plane from an angle and a length. */
static __inline__ vu0_q heading(vu0_q v, f32 angle, f32 length) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

/* Lets a body slide on slippery ground, faster the longer it has stood there: away from the slippery corners among its four, else down the slope. In the second case way is read before it is set, as on the disc: only its w is left. */
void walker_slide_on_slippery(Moby *moby, Vars *vars) {
    Kind *kind;
    vu0_q center, way;
    f32 ratio, speed;
    s32 count;
    s32 i;
    vu0_q *velocity;

    if (!surface_is_slippery(vars->surface)) {
        if (vars->slide != 0) {
            vars->slide--;
        }
        return;
    }
    if (vars->f41 != 0) {
        return;
    }
    kind = vars->kind;
    if (vars->slide < 25) {
        vars->slide++;
    }
    ratio = share(vars->slide, 25.0f);
    ratio = ratio < 1.0f ? ratio : 1.0f;
    ratio = ratio > 0.0f ? ratio : 0.0f;
    speed = ratio * 0.13000001f;
    count = 0;
    center = vu0_zero_r();
    for (i = 0; i < 4; i++) {
        if (vars->hit[i] == 0 || !surface_is_slippery(vars->surfaces[i])) {
            center = vu0_add_xyz(center, vars->points[i]);
            count++;
        }
    }
    if (count == 4) {
        if (vars->slide != 0) {
            vars->slide = vars->slide - 2 > 0 ? vars->slide - 2 : 0;
        }
        return;
    }
    if (count != 0 && square_xy(vu0_sub_xyz(center, moby->position)) > 0.010000001f) {
        way = vu0_sub_xyz(vu0_scale_xyz(center, vu0_float_x(1.0f / count)), moby->position);
        way = vu0_set_z(way, vu0_const_x(0));
        way = vu0_resize_xy(&way, speed);
    } else if (vector_xy_any_greater(vars->normal, 0.01f)) {
        way = heading(way, math_atan2_pal(vec_x(vars->normal), vec_y(vars->normal)), speed);
    } else {
        return;
    }
    velocity = kind->velocity(moby->parent);
    *velocity = vu0_set_xy(*velocity, vu0_lerp_xy(*velocity, way, vu0_float_x(ratio * ratio * 0.8f)));
}
