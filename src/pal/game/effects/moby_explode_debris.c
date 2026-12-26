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

typedef struct {
    s32 f0;
    s32 color;
} Particle;

extern s32 D_00222010;
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 rand_int_pal(s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern void particle_spawn_growing(vu0_q *, vu0_q *, s32, s32, s32, f32);
extern Particle *particle_spawn_growing_puff_tinted(vu0_q *, vu0_q *, s32);
extern void debris_chunk_spawn(void *, vu0_q *, vu0_q *);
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

static inline void lift(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

static inline void add_to(vu0_q *v, vu0_q other) {
    *v = vu0_add_xyz(*v, other);
}

/* A number times a factor. */
static inline f32 times(f32 factor, f32 value) {
    return value * factor;
}

/* Bursts a destroyed object apart: glowing sparks, a cloud of colored particles and, when big,
   extra debris. */
void moby_explode_debris(Moby *moby, s32 big) {
    vu0_q velocity;
    vu0_q drift;
    vu0_q place;
    vu0_q out;
    vu0_q debrisPlace;
    vu0_q debrisOut;
    Particle *particle;
    s32 color;
    s32 i;
    s32 n;
    f32 a;

    for (i = 0; i < (big ? 40 : 20);) {
        i++;
        velocity = vector_from_angles_pal(&D_00222010, rand_range_pal(0.0f, 0.37f), rand_angle_pal(), rand_angle_pal());
        lift(&velocity, rand_range_pal(0.35f, 0.6f));
        add_to(&velocity, moby->pos.q);
        drift = vector_from_angles_pal(&D_00222010, rand_range_pal(0.002f, 0.020000001f), rand_angle_pal(), rand_angle_pal());
        particle_spawn_growing(&velocity, &drift, 0x4F20507F, 0x102F, rand_int_pal(25, 47), 150000.0f);
    }
    color = (moby->oclass == 0x1BC3 || moby->oclass == 0x10E) ? 0x7F306060 : 0x7F606060;
    for (i = 0; i < (big ? 40 : 20); i++) {
        put_x(&place, vu0_load_f(&moby->pos.f.x) + rand_range_signed_pal(0.0f, 0.15f));
        put_y(&place, vu0_lane_y(moby->pos.q) + rand_range_signed_pal(0.0f, 0.15f));
        put_z(&place, vu0_lane_z(moby->pos.q) + rand_range_signed_pal(0.0f, 0.15f));
        a = times(0.16000001f, rand_range_pal(0.9f, 1.1f));
        out = vector_level_from_angle(&D_00222010, a, rand_angle_pal());
        put_z(&out, times(0.18f, rand_range_pal(0.9f, 1.1f)));
        particle = particle_spawn_growing_puff_tinted(&place, &out, 250);
        if (particle) {
            particle->color = color;
        }
    }
    if (big) {
        for (n = 0; n < 8; n++) {
            put_x(&debrisPlace, vu0_load_f(&moby->pos.f.x) + rand_range_signed_pal(0.0f, 0.2f));
            put_y(&debrisPlace, vu0_lane_y(moby->pos.q) + rand_range_signed_pal(0.0f, 0.2f));
            put_z(&debrisPlace, vu0_lane_z(moby->pos.q) + rand_range_signed_pal(0.0f, 0.2f));
            a = times(0.070000008f, rand_range_pal(0.9f, 1.1f));
            debrisOut = vector_level_from_angle(&D_00222010, a, rand_angle_pal());
            put_z(&debrisOut, times(0.09f, rand_range_pal(0.9f, 1.1f)));
            debris_chunk_spawn(moby, &debrisPlace, &debrisOut);
        }
    }
    vehicle_release_rider(moby);
}
