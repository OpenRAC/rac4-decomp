/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q sphere;
    vu0_q position;
} Moby;

extern vu0_q D_221280;
extern vu0_q D_L00_00222390;
extern vu0_q collision_hit_point[3];

extern void moby_emit_drifting_volume_particles(void *, Moby *, vu0_q, s32, u32, s32, s32, f32);
extern s32 timer_tick_byte(u8 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 moby_get_random_surface_points(Moby *, vu0_q *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, Moby *, s32, u32);
extern void effect_spawn_impact_burst(void *, vu0_q, vu0_q, f32, u32, u32, s32, s32);

/* Scales w by the x lane of scale. */
static __inline__ vu0_q scale_w(vu0_q v, vu0_q scale) {
    __asm__("vmulx.w %0, %0, %1x" : "+j"(v) : "j"(scale));
    return v;
}

/* A vector, with a copy on the stack. */
static __inline__ vu0_q kept(vu0_q v) {
    vu0_q saved[1];

    saved[0] = v;
    return v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q unit = v, *p = &unit;
    vu0_q saved[2], sum, r;
    s32 acc, q;

    sum = vu0_sum_acc(vu0_mul(*p, *p), vu0_ones(), acc);
    saved[0] = sum;
    __asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
    if (vu0_low_word(sum)) {
        vu0_wait_times_q(r, *p, q);
        *p = r;
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(r));
        *p = saved[1] = r;
    }
    return unit;
}

/* The xyz dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Now and then lets three bolts jump from an object's surface to the ground around it. */
void moby_ground_lightning_update(void *unused, Moby *owner, u8 *timer, void *source, s32 low, s32 high, u32 color, s32 glow) {
    vu0_q points[3];
    vu0_q sphere, up, v;
    s32 i, n;

    if (owner == NULL) {
        return;
    }
    if (glow) {
        moby_emit_drifting_volume_particles(&D_221280, owner, D_L00_00222390, 0xFFFF, color, 2, 3, 1.0f);
    }
    if (timer_tick_byte(timer)) {
        *timer = (rand_int_pal(low, high) * 5 + 2) / 6;
        sphere = owner->sphere;
        sphere = vu0_scale_xyz(sphere, vu0_lit_x(0.0009765625f));
        sphere = scale_w(sphere, vu0_lit_x(0.0009765625f));
        v = vu0_rotated_axis();
        for (n = 2; n != -1; n--) { /* the constructor of the points */
        }
        up = kept(v);
        moby_get_random_surface_points(owner, points, 3, -1);
        for (i = 0; i < 3; i++) {
            vu0_q from, to, normal, way;

            v = vu0_sub_xyz(points[i], sphere);
            from = v;
            way = vu0_resize_at(&from, vec_w(sphere) * rand_range_pal(1.0f, 2.0f));
            from = way;
            to = vu0_scale_xyz(up, vu0_float_x(dot(way, up)));
            from = vu0_sub_xyz(from, to);
            to = vu0_scale(up, vu0_float_x(-vec_w(sphere) * 3.0f));
            from = vu0_add_xyz(from, vu0_add_xyz(owner->position, vu0_scale_xyz(up, vu0_const_x(0x3DCCCCCD))));
            to = vu0_add_xyz(to, owner->position);
            coll_test_line(&from, &to, 0x82, owner, 0);
            from = collision_hit_point[0];
            normal = unit_of(collision_hit_point[2]);
            ribbon_moby_request_spawn(&D_221280, &points[i], &from, *timer - 2, 2, 1, source, owner, 0, color);
            effect_spawn_impact_burst(&D_221280, from, normal, 1.0f, 0x7F808080, 0x808080, 1, 1);
        }
    }
}
