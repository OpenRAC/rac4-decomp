/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 link_length, f4, f8, fC, f10;
    u8 b14, b15, b16, b17;
} ChainShape;

static __inline__ vu0_q max_z(vu0_q v, f32 z) {
    vu0_q t = vu0_float_x(z);
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(t));
    return v;
}

s32 flail_transition_frames_l01 = 0x19;
f32 D_L01_002216C0 = 1.0f;
extern void rope_params_lerp(ChainShape *, void *, void *, f32);
extern void moby_joint_world_position_pal(void *, s32, vu0_q *);
extern void chain_link_constrain(vu0_q *, vu0_q *, s32, s32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);

static __inline__ void add_to(vu0_q *r, const vu0_q *v, const vu0_q *w) {
    *r = vu0_add_xyz(*v, *w);
}

/* Simulates one frame of the hanging rope of the object. */
void flail_chain_simulate(u8 *moby) {
    ChainShape shape;
    vu0_q joint;
    u8 *vars = *(u8 **)(moby + 0xAC);
    vu0_q *points = (vu0_q *)vars;
    vu0_q *now, *before, *from, *point;
    vu0_q step, gravity;
    s32 first, n, m, low, i, j, k, next;

    rope_params_lerp(&shape, *(void **)(vars + 0x320), *(void **)(vars + 0x324), (f32)*(u16 *)(moby + 0x6A) / (f32)((flail_transition_frames_l01 * 5 + 2) / 6));
    if (*(u16 *)(moby + 0x6A) < (flail_transition_frames_l01 * 5 + 2) / 6) {
        shape.f8 = D_L01_002216C0;
    }
    gravity = vu0_join(vu0_pair_const_q(0, 0), vu0_z_and_zero(shape.f4));
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) & 0xFFFD;
    moby_joint_world_position_pal(moby, 0, &joint);
    points[0] = joint;
    points[24] = joint;
    step = vu0_resize_copy(*(vu0_q *)(moby + 0xC0), shape.link_length);
    for (n = 1; n < shape.b15; n++) {
        add_to(&points[n], &points[n - 1], &step);
        points[n + 24] = points[n];
    }
    first = shape.b15;
    now = points + first;
    before = points + (first + 24);
    for (m = first; m < 20; m++, now++, before++) {
        vu0_q old = *now;
        vu0_q move = vu0_sub_xyz(old, *before);

        move = vu0_scale_xyz(move, vu0_float_x(shape.f8));
        *now = vu0_add_xyz(old, move);
        *now = vu0_add_xyz(*now, vu0_from_quad(gravity));
        *before = old;
    }
    for (k = 0; k < shape.b14; k++) {
        for (from = points, i = 0; i < 19; from++, i = next) {
            j = 1;
            next = i + 1;
            if (shape.b17 != 0 && next < 20) {
                do {
                    f32 dist = (f32)j * shape.link_length;

                    chain_link_constrain(from, from + j, !(i < shape.b15), !(i + j < shape.b15), dist * dist);
                    j++;
                } while (shape.b17 >= j && i + j < 20);
            }
        }
    }
    for (low = shape.b15 - 2, point = points; low < 20; low++, point++) {
        f32 height = collision_ground_height(points[low], 2, 0, 0.5f, 32.0f) + 0.1f;

        *(f32 *)(vars + 0x338) = height;
        *point = max_z(*point, height);
    }
}
