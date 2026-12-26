/* cflags: -mvu0-use-vf0-vf4 */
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
    Class *moby_class;
    u8 pad28[0x98 - 0x28];
    s32 collision_data;
    u8 pad9C[0xBC - 0x9C];
    s16 class_id;
    u8 padBE[2];
    vu0_q rotation_axes[3];
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *hit_moby;
    u8 pad1C[4];
    vu0_q hit_point;
} Hit;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Object *, s32);
extern f32 collision_ground_height(vu0_q, s32, Object *, f32, f32);
extern Hit trace_result;

/* Returns the height of the ground at a point below an object, or of what lies under a platform there if that is lower. */
f32 capture_point_ground_height(Object *o, vu0_q point) {
    vu0_q start[1], end[1];
    s32 solid = o->collision_data != 0;
    f32 z;
    u32 axes;
    vu0_q two;

    o->collision_data = 0;
    z = collision_ground_height(point, 0, 0, 2.0f, 32.0f);
    axes = (u32)o->rotation_axes;
    two = vu0_const_x(0x40000000);
    start[0] = vu0_add_xyz(point, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), two));
    end[0] = vu0_sub_xyz(point, vu0_scale_xyz(*(vu0_q *)(axes + 0x20), two));
    if (coll_test_line(start, end, 0x2082, o, 0)) {
        vu0_q *hit = &trace_result.hit_point;
        f32 height = vu0_lane_z(*hit);
        Object *ground = ((Object **)hit)[-2];

        if (ground != 0) {
            if (ground->class_id == 0x1A63 || ground->class_id == 0x2555 || ground->class_id == 0x2556 || ground->class_id == 0x20C7
                || ground->class_id == 0x2107 || ground->class_id == 0x2557) {
                if (coll_test_line(start, end, 0x82, trace_result.hit_moby, 0)) {
                    height = vu0_lane_z(trace_result.hit_point);
                }
            }
        }
        if (height < z) {
            z = height;
        }
    }
    if (solid) {
        o->collision_data = o->moby_class->collision;
    }
    return z;
}
