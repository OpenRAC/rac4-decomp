/* Not matching yet: SIZE ours 1344 / disc 1352 (tools/try_func.py func_L01_004F32D0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q place;
    u8 pad10[0x10];
    vu0_q normal;
} Contact;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 depth;
} Vars;

extern Contact D_00242360;
extern vu0_q D_00242380;

extern f32 func_L01_004EE5D8(Moby *, Vars *);
extern s32 func_L01_004EFE08(vu0_q, vu0_q);
extern f32 func_L01_004F3028(vu0_q, s32 *, f32);
extern s32 func_L01_004F3220(s32);
extern s32 func_004534D0(s32 *);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector with a new length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

static __inline__ f32 distance_at(const vu0_q *a, const vu0_q *b) {
    return length_of(vu0_sub_xyz(*a, *b));
}
static __inline__ vu0_q between(vu0_q v, vu0_q way, f32 t) {
    return vu0_add_xyz(v, vu0_scale_xyz(way, vu0_float_x(t)));
}
/* Moves the wanted place of an object to one that it can reach: along a wall that is in the way, and back towards the
   object where the ground is too deep. */
void func_L01_004F32D0(Moby *moby, Vars *vars, vu0_q *wanted) {
    s32 kind;
    s32 timer;
    vu0_q target, goal, from, way, hit, position;
    f32 height, depth, length;
    s32 i;

    position = moby->position;
    goal = vu0_max_z(*wanted, vu0_float_x(vec_z(position)));
    target = goal;
    from = vu0_copy_z(position, target);
    height = func_L01_004EE5D8(moby, vars) - 0.5f;
    timer = 0;
    if (func_L01_004EFE08(from, target)) {
        vu0_q slide, across, gap;

        across = vu0_sub_xyz(target, from);
        hit = vu0_add_xyz(vu0_resize_copy(across, -0.1f), D_00242360.place);
        vu0_normalize(&D_00242360.normal);
        slide = vu0_sub_xyz(across, vu0_scale_xyz(D_00242380, vu0_float_x(dot(across, D_00242380))));
        target = vu0_add_xyz(resized(slide, length_of(vu0_sub_xyz(goal, hit))), hit);
        if (func_L01_004EFE08(hit, target)) {
            target = vu0_add_xyz(resized(vu0_sub_xyz(target, hit), -0.1f), D_00242360.place);
        }
    }
    *wanted = target;
    depth = func_L01_004F3028(target, &kind, 1.5f);
    if (func_L01_004F3220(kind) == 0) {
        timer = 1;
        depth = 0.0f;
    }
    if (vars->depth - depth < height) {
        vu0_normalize(&D_00242380);
        if (vu0_lane_z(D_00242380) > 0.6f) {
            return;
        }
    }
    way = vu0_sub_xyz(target, from);
    for (i = 1; i < 4; i++) {
        vu0_q at;
        vu0_q place = between(moby->position, way, 1.0f - i * 0.25f);

        at = vu0_to_quad(place);
        depth = func_L01_004F3028(at, &kind, 1.5f);
        if (func_L01_004F3220(kind) == 0) {
            if (timer > 0) {
                *wanted = at;
            } else if (timer == 0) {
                timer = 1;
            }
        } else if (vars->depth - depth < height) {
            vu0_normalize(&D_00242380);
            if (vu0_lane_z(D_00242380) > 0.6f) {
                *wanted = at;
                return;
            }
        } else if (timer > 0) {
            *wanted = place;
        }
        if (func_004534D0(&timer)) {
            timer = -1;
        }
    }
}
