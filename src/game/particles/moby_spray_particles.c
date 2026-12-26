/* cflags: @stackargs -mvu0-use-vf0-vf3 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"

typedef union {
    vu0_q quad;
    struct {
        f32 x, y, z, w;
    } f;
} Point;

typedef struct {
    Point a;
    vu0_q b;
} Volume;

extern s32 moby_collect_volumes(void *, void *);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 moby_random_points_in_volumes(void *, s32, void *, void *, f32);
extern u8 *particle_spawn_falling_puff(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 D_00222010;
extern u8 *particle_texture_lists[];

/* A vector with 1 in w. */
static __inline__ vu0_q with_w_one(vu0_q v) {
    return vu0_set_w(v, vu0_unit_r());
}

/* Puts 1 into w of a vector. */
static __inline__ void set_w_one(vu0_q *v) {
    *v = vu0_set_w(*v, vu0_unit_r());
}

static inline vu0_q add_velocity(vu0_q velocity, const vu0_q *drift) {
    return vu0_add_xyz(velocity, *drift);
}

static inline vu0_q spray_velocity(f32 speed) {
    f32 r1 = rand_angle();
    f32 r2 = rand_angle();

    return vector_from_angles(&D_00222010, speed, r1, r2);
}

void moby_spray_particles(void *moby, vu0_q drift, void *mask, s32 colour, s32 min_life, s32 max_life, s32 list, f32 strength,
                   s32 slot, s32 type) STACK_ARGS;

/* Sprays textured particles from a moby's volumes, or from random points inside it when it has none. */
void moby_spray_particles(void *moby, vu0_q drift, void *mask, s32 colour, s32 min_life, s32 max_life, s32 list, f32 strength,
                   s32 slot, s32 type) {
    vu0_q points[8];
    vu0_q a;
    vu0_q b;
    vu0_q c;
    vu0_q c2;
    vu0_q d;
    vu0_q a2;
    Volume *volume;
    s32 count;
    s32 n;
    s32 i, k;
    f32 r1, r2;
    u8 *particle;

    count = moby_collect_volumes(moby, 0);
    if (count) {
        volume = (Volume *)0x70000000;
        for (n = 0; n < count; n++, volume++) {
            if (vec_w(volume->b) == 0.0f) {
                a = volume->a.quad;
                set_w_one(&a);
                vector_random_speed(&b, 0.0f, vu0_load_f(&volume->a.f.w));
                a = vu0_add_xyz(a, b);
                r1 = rand_angle();
                r2 = rand_angle();
                {
                    vu0_q tmp = vector_from_angles(&D_00222010, strength * 0.016666668f, r1, r2);

                    c = tmp;
                }
                c = add_velocity(c, &drift);
                c = vu0_add_z_lit(c, 0.0033333336f);
                particle = particle_spawn_falling_puff(&a, &c, rand_int(min_life, max_life), colour, 1, 0x2F, 0, 1, 84000.0f, 168000.0f, 0.0f);
                if (particle) {
                    particle[3] = type ? type : (rand_below(2) ? 0x48 : 0x44);
                    particle[2] = particle_texture_lists[list][slot];
                }
            } else {
                vu0_q q = with_w_one(volume->b);
                vu0_q p = volume->a.quad;
                f32 t = rand_range(0.0f, 1.0f);
                f32 r, x, y, z;

                c2 = vu0_lerp_xyz(with_w_one(p), q, vu0_float_x(t));
                r = vu0_load_f(&volume->a.f.w) * 0.4f;
                x = rand_range(-r, r);
                y = rand_range(-r, r);
                z = rand_range(-r, r);
                c2 = vu0_add_xyz(c2, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
                r1 = rand_angle();
                r2 = rand_angle();
                {
                    vu0_q tmp = vector_from_angles(&D_00222010, strength * 0.016666668f, r1, r2);

                    d = tmp;
                }
                d = add_velocity(d, &drift);
                d = vu0_add_z_lit(d, 0.0033333336f);
                particle = particle_spawn_falling_puff(&c2, &d, rand_int(min_life, max_life), colour, 1, 0x2F, 0, 1, 63000.00390625f, 126000.0078125f, 0.0f);
                if (particle) {
                    particle[3] = type ? type : (rand_below(3) ? 0x48 : 0x44);
                    particle[2] = particle_texture_lists[list][slot];
                }
            }
        }
    } else {
        for (k = 7; k != -1; k--) {
        }
        count = moby_random_points_in_volumes(moby, 8, points, mask, 6.0f);
        if (count) {
            for (i = 0; i < count; i++) {
                a2 = spray_velocity(0.030000001f);
                a2 = add_velocity(a2, &drift);
                a2 = vu0_add_z_lit(a2, 0.0066666672f);
                particle = particle_spawn_falling_puff(&points[i], &a2, rand_int(12, 18), colour, 1, 0x2F, 0, 1, 84000.0f, 168000.0f, 0.0f);
                if (particle) {
                    particle[3] = type ? type : (rand_below(2) ? 0x48 : 0x44);
                    particle[2] = particle_texture_lists[list][slot];
                }
            }
        }
    }
}
