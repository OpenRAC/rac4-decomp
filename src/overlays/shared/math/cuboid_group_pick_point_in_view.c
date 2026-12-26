/* cflags: -mno-split-addresses -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q edges[3];
    vu0_q point;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *spots;
} CuboidGroup;

extern Cuboid *level_cuboids[1];
extern s32 rand_int(s32, s32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern void box_pick_ground_point(Cuboid *, void *, void *);

/* Adds y to all lanes and z to x. Only x, the sum of the three, is used. */
static __inline__ vu0_q sum_lanes(vu0_q v, vu0_q ones) {
    __asm__("vadday.xyzw ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(v) : "j"(ones));
    return v;
}

static __inline__ f32 total(vu0_q v, vu0_q ones) {
    vu0_q saved[1];
    v = sum_lanes(v, ones);
    saved[0] = v;
    return vu0_read_x(v);
}

/* Picks a point on one of the group's cuboids: a random one of those wholly in view, else of
   those partly in view, else of all. Does nothing for an empty group or one of more than 31. */
void cuboid_group_pick_point_in_view(CuboidGroup *group, void *out, void *keep_height) {
    s32 visible = 0;
    s32 visibleMask = 0;
    s32 partly_count = 0;
    s32 partly_mask = 0;
    s32 i;

    if ((u16)(group->count - 1) >= 31) {
        return;
    }
    for (i = 0; i < group->count; i++) {
        Cuboid *spot = &level_cuboids[0][group->spots[i]];
        vu0_q ones = vu0_ones();
        f32 a = total(spot->edges[0], ones);
        f32 b = total(spot->edges[1], ones);
                s32 state;
        a = b < a ? b : a;
        b = total(spot->edges[2], ones);
        a = b < a ? b : a;
        state = camera_test_sphere(vu0_set_w(spot->point, vu0_w_float(a)), 64.0f, 0);
        if (state >= 0) {
            partly_count++;
            partly_mask |= 1 << i;
            if (state > 0) {
                visible++;
                visibleMask |= 1 << i;
            }
        }
    }
    if (partly_count > 0) {
        s32 pick;
        s32 bit;
        if (visible <= 0) {
            visible = partly_count;
            visibleMask = partly_mask;
        }
        pick = rand_int(0, visible - 1);
        bit = 0;
        while (pick != -1) {
            pick -= (visibleMask >> bit) & 1;
            if (pick != -1) {
                bit++;
            }
        }
        box_pick_ground_point(&level_cuboids[0][group->spots[bit]], out, keep_height);
    } else {
        box_pick_ground_point(&level_cuboids[0][group->spots[rand_int(0, group->count - 1)]], out, keep_height);
    }
}
