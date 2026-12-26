/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x10];
    union {
        vu0_q q;
        struct {
            f32 x;
            f32 y;
            f32 z;
        } f;
    } pos;
    u8 pad20[0xBC - 0x20];
    s16 oclass;
} Moby;

extern s32 D_00222010;
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 rand_int_pal(s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void particle_spawn_growing(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern u8 *particle_spawn_growing_puff(vu0_q *, vu0_q *, s32);
extern void vehicle_release_rider(void *);

static inline void put_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}

static inline void put_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}

static inline void put_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

static inline f32 times(f32 a, f32 b) {
    return a * b;
}

static inline void lift(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

static inline void add_to(vu0_q *v, vu0_q other) {
    *v = vu0_add_xyz(*v, other);
}

/* Bursts a destroyed object apart: glowing sparks and a cloud of particles, more of both when it is big. */
void vehicle_explode_sprays(Moby *moby, s32 big) {
    vu0_q velocity;
    vu0_q drift;
    vu0_q place;
    vu0_q out;
    s32 i;
    f32 a;

    for (i = 0; i < (big ? 40 : 20);) {
        i++;
        velocity = vector_from_angles_pal(&D_00222010, rand_range_pal(0.0f, 0.37f), rand_angle_pal(), rand_angle_pal());
        lift(&velocity, rand_range_pal(0.35f, 0.6f));
        add_to(&velocity, moby->pos.q);
        drift = vector_from_angles_pal(&D_00222010, rand_range_pal(0.002f, 0.020000001f), rand_angle_pal(), rand_angle_pal());
        particle_spawn_growing(&velocity, &drift, 0x4F20507F, 0x102F, rand_int_pal(25, 47), 150000.0f);
    }
    for (i = 0; i < (big ? 50 : 30);) {
        i++;
        put_x(&place, vu0_load_f(&moby->pos.f.x) + rand_range_signed_pal(0.0f, 0.15f));
        put_y(&place, vu0_lane_y(moby->pos.q) + rand_range_signed_pal(0.0f, 0.15f));
        put_z(&place, vu0_lane_z(moby->pos.q) + rand_range_signed_pal(0.0f, 0.15f));
        a = times(rand_range_pal(0.9f, 1.1f), 0.16000001f);
        out = vector_level_from_angle(&D_00222010, a, rand_angle_pal());
        put_z(&out, times(rand_range_pal(0.9f, 1.1f), 0.18f));
        particle_spawn_growing_puff(&place, &out, 250);
    }
    if (big) {
        vehicle_release_rider(moby);
    }
}
