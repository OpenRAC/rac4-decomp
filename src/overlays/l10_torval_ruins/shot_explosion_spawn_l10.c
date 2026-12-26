/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_10.h"
#include "names/levels.h"
#include "names/resident_data.h"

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

extern ShatterExplosionDesc shot_trail_effect_defaults;
extern s32 zero_vector[2];
extern s32 game_state;

extern u8 *moby_get_motion_vars(Moby *);
extern s32 func_L00_005A00F8(void);
extern void shatter_explosion_spawn_simple(ShatterExplosionDesc *, s32);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_spawn_particles(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Returns the vector (0, 0, 1, 0). */
static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

/* Scales the xyz of a vector by factor in place. */
static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Explosion of a shot: a trail burst, and three to seven pieces thrown away from the ground, with a burst and a flash. */
void shot_explosion_spawn_l10(Moby *moby) {
    ShatterExplosionDesc trail;
    vu0_q velocity;
    s32 piece_count;
    s32 i;
    vu0_q throw_velocity = *(vu0_q *)zero_vector;
    u8 *owner = moby_get_motion_vars(moby);
    vu0_q offset;

    if (owner != NULL) {
        throw_velocity = *(vu0_q *)(owner + 0x120);
    }
    offset = vu0_set_z(throw_velocity, vu0_const_x(0x4189999A));
    trail = shot_trail_effect_defaults;
    trail.scale = rand_range(8.0f, 20.0f);
    trail.piece_speed = 6.0f;
    trail.f74 = 8.0f;
    trail.plane_normal = up_axis();
    trail.f30 = 10.0f;
    trail.first_life_min = 0x46;
    trail.first_life_max = 0x6E;
    trail.fuse_frames = 2;
    trail.second_size = 1.0f;
    trail.second_life = 0xF;
    trail.f48 = 0x28;
    trail.first_count_min = 0x14;
    trail.first_count_max = 0x1E;
    trail.spawn_distance = 4.0f;
    trail.position = moby->pos;
    shatter_explosion_spawn_simple(&trail, 0x14);
    piece_count = rand_int(3, 7);
    for (i = 0; i < piece_count; i++) {
        vu0_q *v = &velocity;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = trail.plane_normal;
        scale_by(v, vu0_lit_x(0.002777778f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range(3.0f, 7.0f) * 0.016666668f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range(10.0f, -10.0f) * 0.016666668f));
        velocity = vu0_scale_xyz(trail.plane_normal, vu0_lit_x(0.083333336f));
        mode = rand_below(3) ? 0 : 2;
        piece = func_00414308(&trail.position, v, rand_int(0x78, 0x96), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range(0.75f, 1.25f);
        }
    }
    explosion_spawn(moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 2.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800,
                  0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *(vu0_q *)zero_vector);
    moby_spawn_particles(moby, 0x1FFF, offset, 1, 0x14, -1.0f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
    if (func_L00_005A00F8() != 0 || game_state == 1) {
        sound_play_moby(0, 0x110, moby);
    } else {
        sound_play_moby(0, 0, moby);
    }
}
