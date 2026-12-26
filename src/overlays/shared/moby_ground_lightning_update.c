/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q sphere;
    vu0_q position;
} Moby;

typedef struct {
    vu0_q point;
    vu0_q moby;
    vu0_q normal;
} Hit;

extern s32 D_00222B20[2];
extern s32 D_00222B50[2];
extern Hit collision_hit_point;
extern void coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, s32, void *, s32, s32);
extern void moby_emit_drifting_volume_particles(void *, void *, vu0_q, s32, s32, s32, s32, f32);
extern s32 timer_tick_byte(u8 *);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_get_random_surface_points(void *, vu0_q *, s32, s32);
extern void effect_spawn_impact_burst(void *, vu0_q, vu0_q, f32, s32, s32, s32, s32);

/* The dot product of two vectors. */
static __inline__ f32 dot3(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(saved[0]);
}

/* Multiplies a vector's w by a number. */
static __inline__ vu0_q scale_w(vu0_q v, vu0_q k) {
    __asm__("vmulx.w %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* A vector with its length made 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_normalize_by(&v, vu0_ones());
    return v;
}

/* Lets lightning jump from points of an object to the ground below it, at random times: a bolt and a flash where it
   strikes for each of three points. */
void moby_ground_lightning_update(void *unused, Moby *moby, u8 *timer, s32 color, s32 low, s32 high, s32 next, s32 sparks) {
    if (moby != 0) {
        if (sparks != 0) {
            moby_emit_drifting_volume_particles(D_00222B20, moby, *(vu0_q *)D_00222B50, 0xFFFF, next, 2, 3, 1.0f);
        }
        if (timer_tick_byte(timer)) {
            vu0_q points[3];
            vu0_q sphere;
            vu0_q up;
            vu0_q way;
            s32 i;
            s32 n;

            vu0_q lift;

            *timer = rand_int(low, high);
            sphere = moby->sphere;
            sphere = vu0_scale_xyz(sphere, vu0_lit_x(0.0009765625f));
            sphere = scale_w(sphere, vu0_lit_x(0.0009765625f));
            for (n = 2; n != -1; n--) {
                way = vu0_rotated_axis();
                /* FAKEMATCH: nobody reads this value of up, and its store leaves no code. The disc makes the vector of ones in
                 * front of this empty loop, long before its first use: GCC moves the constant out of the loop before flow
                 * drops the dead store, and no plain form without a use of it here gives that. */
                up = vu0_ones();
            }
            lift = vu0_const_x(0x3DCCCCCD);
            {
                vu0_q axis[1];

                axis[0] = way;
                up = way;
            }
            moby_get_random_surface_points(moby, points, 3, -1);
            for (i = 0; i < 3; i++) {
                vu0_q from;
                vu0_q to;
                vu0_q normal;
                f32 length;

                way = points[i];
                way = vu0_sub_xyz(way, sphere);
                from = way;
                length = vec_w(sphere) * rand_range(1.0f, 2.0f);
                from = vu0_resize_copy(from, length);
                to = vu0_scale_xyz(up, vu0_float_x(dot3(from, up)));
                from = vu0_sub_xyz(from, to);
                to = vu0_scale(up, vu0_float_x(-vec_w(sphere) * 3.0f));
                from = vu0_add_xyz(from, vu0_add_xyz(moby->position, vu0_scale_xyz(up, lift)));
                to = vu0_add_xyz(to, moby->position);
                coll_test_line(&from, &to, 0x82, moby, 0);
                from = collision_hit_point.point;
                normal = unit_of(collision_hit_point.normal);
                ribbon_moby_request_spawn(D_00222B20, &points[i], &from, *timer - 2, 2, 1, color, moby, 0, next);
                effect_spawn_impact_burst(D_00222B20, from, normal, 1.0f, 0x7F808080, 0x808080, 1, 1);
            }
        }
    }
}
