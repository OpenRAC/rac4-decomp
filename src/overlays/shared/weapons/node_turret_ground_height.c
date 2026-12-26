/* cflags: -fno-gcse -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
} Hit;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Object *, s32);
extern f32 collision_ground_height(vu0_q, s32, Object *, f32, f32);
extern Hit trace_result;
extern vu0_q collision_hit_point;

/* Returns the height of the ground at a point below an object, without the object itself in the way. */
f32 node_turret_ground_height(Object *o, vu0_q point) {
    vu0_q start[1], end[1];
    s32 solid = o->f98 != 0;
    f32 z;
    u32 axes;
    vu0_q two;

    o->f98 = 0;
    z = collision_ground_height(point, 0, 0, 2.0f, 32.0f);
    axes = (u32)o->fC0;
    two = vu0_const_x(0x40000000);
    start[0] = vu0_add_xyz(point, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), two));
    end[0] = vu0_sub_xyz(point, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), two));
    if (coll_test_line(start, end, 0x2082, o, 0)) {
        Object *ground = trace_result.f18;

        if (ground != 0 && ground->fBC == 0x2075) {
            s32 kept = ground->f98 != 0;

            ground->f98 = 0;
            z = collision_ground_height(point, 0, o, 2.0f, 32.0f);
            if (kept) {
                ground->f98 = ground->f24->collision;
            }
        } else {
            z = vu0_lane_z(collision_hit_point);
        }
    }
    if (solid) {
        o->f98 = o->f24->collision;
    }
    return z;
}
