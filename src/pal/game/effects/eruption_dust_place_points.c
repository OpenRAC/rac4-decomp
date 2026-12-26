/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q axis;
    vu0_q direction;
    vu0_q points[8];
    f32 radius;
    u8 padA4[0x1A];
    u8 facing;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q v;
} Vector;

extern vu0_q coll_hit_normal;
extern s32 D_L00_00222390[2];
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void turn_about(vu0_q *quat, vu0_q axis, f32 angle) {
    *quat = vu0_axis_quat(unit_of(axis), angle * 0.5f);
}

static __inline__ vu0_q spun(const vu0_q *v, vu0_q quat) {
    return vu0_spin_back(*v, vu0_scale_root2(quat));
}

static __inline__ vu0_q rotated(vu0_q v, vu0_q quat) {
    return spun(&v, quat);
}

static __inline__ void turned(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q quat;

    turn_about(&quat, axis, angle);
    *out = rotated(v, quat);
}

static __inline__ void ring(vu0_q *out, f32 angle, f32 reach) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *out = 0;
    *out = vu0_set_x(*out, vu0_float_x(pair[0] * reach));
    *out = vu0_set_y(*out, vu0_float_x(pair[1] * reach));
}

/* FAKEMATCH: the disc saves $s4, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the register order),
 * and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void eruption_dust_place_points(Moby *moby) __attribute__((register_precision(s4, 128)));

/* Spreads eight points round the moby. */
void eruption_dust_place_points(Moby *moby) {
    Vars *vars = moby->vars;
    f32 half = vars->radius * 0.5f;
    f32 reach;
    vu0_q offset;
    s32 i;

    if (vars->facing == 0) {
        f32 height = collision_ground_height(moby->position, 0, 0, 3.0f, 32.0f);

        vars->axis = unit_of(coll_hit_normal);
        vars->axis = vu0_set_w(vars->axis, vu0_w_float(height));
        for (i = 0; i < 8; i++) {
            if (i < 3) {
                reach = rand_range_pal(0.0f, half);
            } else {
                reach = rand_range_pal(half, vars->radius);
            }
            ring(&offset, rand_angle_pal(), reach);
            ((vu0_q *)vars)[i + 2] = vu0_add_xyz(offset, moby->position);
            ((vu0_q *)vars)[i + 2] = vu0_set_z(((vu0_q *)vars)[i + 2], vu0_float_x(vu0_lane_w(vars->axis)));
            ((vu0_q *)vars)[i + 2] = vu0_set_w(((vu0_q *)vars)[i + 2], vu0_w_float(reach));
        }
    } else {
        vu0_q place = moby->position;
        vu0_q target = *(vu0_q *)D_L00_00222390;
        vu0_q way;
        f32 height;

        way = vu0_sub_xyz(target, place);
        height = dot(vars->axis, way);
        way = vu0_scale_xyz(vars->axis, vu0_float_x(height));
        way = vu0_add_xyz(place, way);
        way = vu0_sub_xyz(target, way);
        way = unit_of(way);
        vars->direction = way;
        for (i = 0; i < 8; i++) {
            offset = 0;
            turned(&offset, way, vars->axis, rand_angle_pal());
            if (i < 3) {
                reach = rand_range_pal(0.0f, half);
            } else {
                reach = rand_range_pal(half, vars->radius);
            }
            offset = vu0_scale_xyz(offset, vu0_float_x(reach));
            ((vu0_q *)vars)[i + 2] = vu0_add_xyz(offset, moby->position);
            ((vu0_q *)vars)[i + 2] = vu0_set_w(((vu0_q *)vars)[i + 2], vu0_w_float(reach));
        }
    }
}
