/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xE4];
    f32 height;
} Ground;

typedef struct {
    u8 pad0[0x1C];
    Ground *f1C;
} Vars;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 radius;
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 mode_bits;
    u16 f36;
    u8 pad38[0x78 - 0x38];
    f32 ground_offset;
    f32 shadow_size;
    u8 pad80[0xAC - 0x80];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Object;

typedef struct {
    vu0_q q;
} Vec;

extern s32 coll_test_line(Vec *, Vec *, s32, s32, s32);
extern vu0_q coll_hit_point[];

static __inline__ vu0_q dot(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q r = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = r;
    return r;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Finds the ground below the object: its height above it and the size of its shadow; 0 if none. */
s32 moby_update_ground_shadow(Object *moby) {
    vu0_q saved[1];
    Vec bottom[1], top[1], start[1], end[1];

    if (!(moby->f36 & 0x40)) {
        if (moby->pvars != 0 && (moby->mode_bits & 0x20) && moby->pvars->f1C != 0) {
            f32 ground = moby->pvars->f1C->height;

            if (ground != 0.0f) {
                moby->ground_offset = ground - vu0_lane_z(moby->position);
                moby->shadow_size = larger(moby->radius * 0.000244140625f, 0.2f);
                return 1;
            }
            moby->ground_offset = 0.0f;
            moby->shadow_size = 0.0f;
            return 0;
        }
        bottom->q = moby->position;
        top->q = moby->position;
        bottom->q = vu0_sub_z(bottom->q, vu0_const_x(0x41800000));
        top->q = vu0_add_z(top->q, vu0_const_x(0x3F000000));
        bottom->q = max_z(bottom->q, vu0_const_x(0x3F000000));
        if (!coll_test_line(top, bottom, 0x22, 0, 0)) {
            moby->ground_offset = 0.0f;
            moby->shadow_size = 0.0f;
            return 0;
        }
        moby->ground_offset = vu0_lane_z(coll_hit_point[0]) - vu0_lane_z(moby->position);
        moby->shadow_size = larger(moby->radius * 0.000244140625f, 0.2f);
    } else {
        u32 axes = (u32)moby->axes;
        vu0_q sum;

        start->q = vu0_scale(*(vu0_q *)moby, vu0_const_x(0x3A800000));
        end->q = vu0_scale_xyz(*(vu0_q *)(axes + 0x20), vu0_const_x(0xC1000000));
        end->q = vu0_add_xyz(start->q, end->q);
        if (!coll_test_line(start, end, 0x22, 0, 0)) {
            moby->ground_offset = 0.0f;
            moby->shadow_size = 0.0f;
            return 0;
        }
        sum = dot(vu0_sub_xyz(coll_hit_point[0], moby->position), *(vu0_q *)(axes + 0x20), saved);
        moby->shadow_size = 0.2f;
        vu0_store_x(&moby->ground_offset, sum);
    }
    return 1;
}
