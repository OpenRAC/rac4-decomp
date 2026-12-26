/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q plane_normal;
    f32 f30;
    f32 piece_speed;
    f32 scale;
    s16 first_count_max;
    s16 first_count_min;
    s16 first_life_max;
    s16 first_life_min;
    s16 second_count_max;
    s16 second_count_min;
    s16 f48;
    s16 second_life;
    f32 second_size;
    f32 spawn_distance;
    s32 pad54[3];
    u32 first_color;
    u32 second_color;
    u32 f68;
    s32 alt_blend_chance;
    s16 fuse_frames;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} ShatterExplosionDesc;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern ShatterExplosionDesc burst_trail_effect_defaults;

extern void shatter_explosion_spawn_simple(ShatterExplosionDesc *, s32);
extern vu0_q moby_get_gravity_direction(Moby *, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32,
                         s32, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Returns the unit vector along z. */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

/* Scales the x, y and z of the vector by factor. */
static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground, with a flash. */
void exploding_moby_burst_spawn(Moby *moby) {
    ShatterExplosionDesc trail;
    vu0_q velocity;
    s32 piece_count;
    s32 i;
    f32 speed;

    trail = burst_trail_effect_defaults;
    speed = 0.16666667f;
    trail.scale = rand_range(0.4f, 1.0f);
    trail.piece_speed = 1.0f;
    trail.f74 = 1.4f;
    trail.plane_normal = moby_get_gravity_direction(moby, 0);
    trail.f30 = 10.0f;
    trail.first_life_min = 0x23;
    trail.first_life_max = 0x2D;
    trail.fuse_frames = 2;
    trail.second_size = 0.45f;
    trail.f48 = 0x28;
    trail.first_count_min = 0xA;
    trail.second_life = 0xF;
    trail.first_count_max = 0xF;
    trail.spawn_distance = 2.0f;
    trail.position = moby->pos;
    shatter_explosion_spawn_simple(&trail, 5);
    piece_count = rand_int(3, 7);
    for (i = 0; i < piece_count; i++) {
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = vu0_scale_xyz(moby_get_gravity_direction(moby, 0), vu0_float_x(speed * 0.016666668f));
        a = *(vu0_q *)(basis + 0x20);
        scale_by(&a, vu0_float_x(rand_range(3.0f, 7.0f) * 0.016666668f));
        velocity = a;
        b = *(vu0_q *)(basis + 0x10);
        scale_by(&b, vu0_float_x(rand_range(5.0f, -5.0f) * 0.016666668f));
        velocity = b;
        velocity = vu0_scale_xyz(moby_get_gravity_direction(moby, 0), vu0_lit_x(0.083333336f));
        mode = rand_below(3) ? 0 : 2;
        piece = func_00414308(&moby->pos, &velocity, rand_int(0x78, 0x96), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range(0.75f, 1.25f);
        }
    }
    moby_break_into_pieces(moby, 0xF, up_axis(), 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f,
                  0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
}
