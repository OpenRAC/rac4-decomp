/* cflags: -fno-gcse -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad0[0x24];
    Class *class_data;
    u8 pad28[0x98 - 0x28];
    s32 collision_data;
    u8 pad9C[0xBC - 0x9C];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
} Hit;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Object *, s32);
extern f32 collision_ground_height(vu0_q, s32, Object *, f32, f32);
extern Hit collision_hit;
extern vu0_q coll_hit_point;

/* Returns the height of the ground at a point below an object, without the object itself in the way. */
f32 node_turret_ground_height_level(Object *o, vu0_q point) {
    vu0_q start[1], end[1];
    s32 solid = o->collision_data != 0;
    f32 z;
    u32 axes;
    vu0_q two;

    o->collision_data = 0;
    z = collision_ground_height(point, 0, 0, 2.0f, 32.0f);
    axes = (u32)o->basis;
    two = vu0_const_x(0x40000000);
    start[0] = vu0_add_xyz(point, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), two));
    end[0] = vu0_sub_xyz(point, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), two));
    if (coll_test_line(start, end, 0x2082, o, 0)) {
        Object *ground = collision_hit.moby;

        if (ground != 0 && ground->class_id == 0x2075) {
            s32 kept = ground->collision_data != 0;

            ground->collision_data = 0;
            z = collision_ground_height(point, 0, o, 2.0f, 32.0f);
            if (kept) {
                ground->collision_data = ground->class_data->collision;
            }
        } else {
            z = vu0_lane_z(coll_hit_point);
        }
    }
    if (solid) {
        o->collision_data = o->class_data->collision;
    }
    return z;
}
