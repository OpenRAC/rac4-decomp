/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u_offset;
    f32 v_offset;
} Pair;

typedef struct {
    vu0_q f0[32];
    s32 area_index;
    u8 pad204[0x20];
    f32 f224;
    f32 f228;
    s32 pad22C;
    f32 rotation_period;
    s32 pad234;
    f32 u_scale;
    f32 v_scale;
    f32 rotation_sign;
    u8 pad244[0xC];
    Pair layer_offsets[4];
} Vars;

typedef struct {
    u8 pad0[0x30];
    u8 f30;
} Moby;

typedef struct {
    u8 pad0[0x10];
    s16 path_count;
    u8 pad12[0xA];
    s32 *path_ids;
    u8 pad20[0x10];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group areas[1];
} Groups;

typedef struct {
    s32 f0;
    s32 pad4[3];
    vu0_f4 f10[1];
} Path;

typedef struct {
    vu0_f4 f0;
    vu0_f4 f10;
} Step;

extern Groups *level_areas[2];
extern Path *level_splines[];

extern void moby_set_state(void *, s32, s32);

/* The smaller of two numbers. */
static __inline__ f32 least(f32 a, f32 b) { return a > b ? b : a; }
/* The larger of two numbers. */
static __inline__ f32 most(f32 a, f32 b) { return a < b ? b : a; }
/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The address of bounding sphere i. */
static __inline__ vu0_q *sphere_of(Vars *vars, s32 i) {
    return (vu0_q *)((i << 4) + (u32)vars);
}

/* Prepares an object that watches a group of paths: turns its times into rates, and gives each path a sphere round its points. */
void area_fx_init(Moby *moby, Vars *vars) {
    s32 k;
    s32 i;

    moby->f30 = 0xFF;
    for (k = 0; k < 4; k++) {
        vars->layer_offsets[k].u_offset = 0.0f;
        vars->layer_offsets[k].v_offset = 0.0f;
    }
    if (vars->rotation_period != 0.0f) {
        if (vars->rotation_period < 0.0f) {
            vars->rotation_sign = -1.0f;
            vars->rotation_period = -vars->rotation_period;
        } else {
            vars->rotation_sign = 1.0f;
        }
        vars->rotation_period = 360.0f / vars->rotation_period * 60.0f;
        vars->u_scale = 1.0f / vars->u_scale;
        vars->v_scale = 1.0f / vars->v_scale;
    }
    if (vars->f224 != 0.0f) {
        vars->f224 *= 0.016666668f;
    }
    if (vars->f228 != 0.0f) {
        vars->f228 *= 0.016666668f;
    }
    i = 0;
    if (vars->area_index != -1) {
        Group *group = &level_areas[0]->areas[vars->area_index];

        for (; i < group->path_count && i < 32; i++) {
            s32 id = group->path_ids[i];

            if (id >= 0) {
                Path *path = level_splines[id];
                vu0_f4 box_min;
                vu0_f4 box_max;
                f32 radius;
                s32 k;

                *(vu0_q *)&box_min = *(vu0_q *)&path->f10[0];
                *(vu0_q *)&box_max = *(vu0_q *)&path->f10[0];
                for (k = 1; k < path->f0; k++) {
                    box_min.x = least(box_min.x, vu0_lane_x(*(vu0_q *)&((Step *)((vu0_f4 *)path + k))->f10));
                    box_min.y = least(box_min.y, vu0_lane_y(*(vu0_q *)&((Step *)((vu0_f4 *)path + k))->f10));
                    box_min.z = least(box_min.z, vu0_lane_z(*(vu0_q *)&((Step *)((vu0_f4 *)path + k))->f10));
                    box_max.x = most(box_max.x, vu0_lane_x(*(vu0_q *)&((Step *)((vu0_f4 *)path + k))->f10));
                    box_max.y = most(box_max.y, vu0_lane_y(*(vu0_q *)&((Step *)((vu0_f4 *)path + k))->f10));
                    box_max.z = most(box_max.z, vu0_lane_z(*(vu0_q *)&((Step *)((vu0_f4 *)path + k))->f10));
                }
                *sphere_of(vars, i) = vu0_lerp_xyz(*(vu0_q *)&box_min, *(vu0_q *)&box_max, vu0_lit_x(0.5f));
                radius = distance(*(vu0_q *)&box_max, *(vu0_q *)&box_min) * 0.5f;
                *sphere_of(vars, i) = vu0_set_w(*sphere_of(vars, i), vu0_w_float(radius));
            }
        }
    }
    for (; i < 32; i++) {
        vu0_q zero = vu0_pair_const_q(0, 0);

        *sphere_of(vars, i) = vu0_join(zero, zero);
    }
    moby_set_state(moby, 1, -1);
}
