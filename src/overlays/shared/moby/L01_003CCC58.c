/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x4E];
    u8 inside;
    u8 pad4F[5];
    s32 group;
    u8 pad58[0xC];
    f32 depth;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0xC];
    s32 *cuboids;
    u8 pad24[0xC];
} Group;

typedef struct {
    u8 pad0[0x20];
    Group groups[1];
} GroupTable;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    u8 pad40[0x3C];
    f32 radius;
} Cuboid;

typedef struct {
    s32 count;
} Counter;

typedef struct {
    u8 on;
} Flag;

extern GroupTable *D_00222C18[2];
extern s32 draw_camera[2];
extern Cuboid *level_cuboids;
extern vu0_q camera_position;
extern s32 D_00390250[];
extern f32 D_00390350[];
extern u8 D_00390450[];

Moby *D_00220B70 = NULL;
Counter D_00220B78 = { 0 };
u8 D_00220B7C = 0;
u8 D_00220B7D = 0;
u8 D_00220B7E = 0;
s32 D_00220B80 = 0xffffffff;

extern s32 func_00452D98(void *, vu0_q *, f32, f32);
extern s32 func_00472518(vu0_q *, s32, f32 *);
extern void func_L01_003CCA58(s32, s32);
extern s32 func_L01_003CE0F0(s32);

#define DOT(a, b, acc, saved) (saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc), vu0_read_x(saved[0]))

/* The two points' squared distance. */
static __inline__ f32 distance2(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[1];
    vu0_q v = vu0_sub_xyz(*a, *b);
    s32 acc;

    return DOT(v, v, acc, saved);
}

static __inline__ u8 in_view(Cuboid *cuboid) {
    if (func_00452D98(draw_camera, &cuboid->position, 255.0f, cuboid->radius) == -1) {
        return 0;
    }
    return 1;
}

/* Whether a point lies further along a cuboid's first axis than its centre. */
static __inline__ u8 before(const vu0_q *point, const Cuboid *cuboid) {
    vu0_q saved[1];
    s32 acc;
    f32 at = DOT(*point, cuboid->axes[0], acc, saved);
    Flag r;

    r.on = DOT(cuboid->position, cuboid->axes[0], acc, saved) < at;
    return r.on;
}

static __inline__ u8 faces(Cuboid *cuboid) {
    if (before(&camera_position, cuboid)) {
        return 1;
    }
    return 0;
}

/* Finds the cuboids of a group that the camera is in or sees, notes for each its distance and the side the camera is on,
 * and sorts them by distance. */
void func_L01_003CCC58(void) {
    Vars *vars = D_00220B70->vars;
    Group *group;
    s32 i;
    s32 j;

    D_00220B78.count = 0;
    D_00220B7C = 0;
    D_00220B7D = 0;
    D_00220B7E = 0;
    D_00220B80 = -1;
    if (vars->group == -1) {
        if (vars->inside) {
            vars->depth = 1.0f;
        } else {
            vars->depth = 0.0f;
        }
        return;
    }
    group = &D_00222C18[0]->groups[vars->group];
    if (vars->inside) {
        vars->depth = 1.0f;
    }
    for (i = 0; i < group->count; i++) {
        vu0_q hit;

        if (func_00472518(&camera_position, group->cuboids[i], (f32 *)&hit) != 0) {
            D_00220B80 = i;
            if (vu0_lane_x(hit) < 0.0f) {
                vars->depth = 0.0f;
                vars->inside = 0;
            } else {
                vars->inside = 1;
                vars->depth = vu0_lane_x(hit);
            }
        }
        if (D_00220B78.count != 64) {
            Cuboid *cuboid = &level_cuboids[group->cuboids[i]];

            if (in_view(cuboid)) {
                D_00390250[D_00220B78.count] = i;
                D_00390350[D_00220B78.count] = distance2(&cuboid->position, &camera_position);
                if (faces(cuboid)) {
                    D_00220B7C = 1;
                    D_00390450[D_00220B78.count] = 1;
                } else {
                    D_00220B7D = 1;
                    D_00390450[D_00220B78.count] = 0;
                }
                D_00220B78.count++;
            }
        }
    }
    for (j = 0; j < D_00220B78.count; j++) {
        if (D_00390450[j] == 0 && D_00390350[j] < 4096.0f && (vars->inside || func_L01_003CE0F0(j) != 0)) {
            D_00220B7E = 1;
        }
    }
    if (D_00220B78.count != 0) {
        func_L01_003CCA58(0, D_00220B78.count);
    }
}
