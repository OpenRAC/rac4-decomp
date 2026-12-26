/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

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
    s16 f44;
    s16 f46;
    s16 f48;
    s16 second_life;
    f32 second_size;
    f32 spawn_distance;
    s32 pad54[3];
    u32 f60;
    u32 f64;
    u32 f68;
    s32 f6C;
    s16 fuse_frames;
    s16 f72;
    f32 f74;
    s32 pad78[2];
} ShatterExplosionDesc;

typedef struct {
    u8 pad0[0x320];
    s32 f320;
    s32 spawn_link;
    u8 pad328[0x28];
    u8 f350;
    u8 pad351[0xB];
    f32 center_height;
    u8 pad360[0x100];
    u8 f460;
    u8 pad461[0x2A];
    u8 f48B;
} TrooperVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    TrooperVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern ShatterExplosionDesc shot_trail_effect_defaults;
extern s32 D_L00_00222390[2];

extern void shatter_explosion_spawn_simple(ShatterExplosionDesc *, s32);
extern s32 explosion_spawn(vu0_q, f32, f32, f32, s32, s32, s32, s32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_destroy_reward(Moby *);
extern void damage_record_init_level(void *, Moby *, s32, f32);
extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern void spawn_link_release_order_pal(s32, Moby *);
extern void spawn_link_clear_pal(Moby *);
extern void moby_unit_disable_pal(Moby *);
extern void moby_pool_release_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void moby_delete_pal(Moby *);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

static __inline__ vu0_q up_axis(void) {
    vu0_q xy = vu0_pair_const_q(0, 0);
    vu0_q zw = vu0_pair_const_q(0x3F800000, 0);

    return vu0_join(xy, zw);
}

static __inline__ void scale_by(vu0_q *v, vu0_q factor) {
    *v = vu0_scale_xyz(*v, factor);
}

/* Blows the enemy apart: an explosion, 3 to 7 flying pieces and area damage; then returns it to
   state 11 (returns 0) or deletes it (returns 1). */
s32 enemy_blow_up_into_pieces(Moby *moby) {
    ShatterExplosionDesc trail;
    vu0_q velocity;
    s32 count;
    s32 i;
    vu0_q hit[3];
    s32 deleted;
    TrooperVars *pvars = moby->vars;

    moby_destroy_reward(moby);
    trail = shot_trail_effect_defaults;
    trail.scale = rand_range_pal(0.4f, 1.0f);
    trail.piece_speed = 1.0f;
    trail.f74 = 1.4f;
    trail.plane_normal = up_axis();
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
    ((f32 *)&trail.position)[2] += pvars->center_height;
    shatter_explosion_spawn_simple(&trail, 5);
    count = rand_int_pal(3, 7);
    for (i = 0; i < count; i++) {
        vu0_q *v = &velocity;
        u32 basis = (u32)moby->basis;
        vu0_q a;
        vu0_q b;
        s32 mode;
        u8 *piece;

        velocity = trail.plane_normal;
        scale_by(v, vu0_lit_x(0.0040000007f));
        a = *(vu0_q *)(basis + 0x20);
        velocity = vu0_scale_xyz(a, vu0_float_x(rand_range_pal(3.0f, 7.0f) * 0.020000001f));
        b = *(vu0_q *)(basis + 0x10);
        velocity = vu0_scale_xyz(b, vu0_float_x(rand_range_pal(5.0f, -5.0f) * 0.020000001f));
        velocity = vu0_scale_xyz(trail.plane_normal, vu0_lit_x(0.10000001f));
        mode = rand_below_pal(3) ? 0 : 2;
        piece = func_00414308(&trail.position, v, rand_int_pal(0x64, 0x7D), mode, 0, 1);
        if (piece != NULL) {
            *(f32 *)(piece + 0x70) *= rand_range_pal(0.75f, 1.25f);
        }
    }
    explosion_spawn(vu0_add_z(moby->pos, vu0_load_x(pvars->center_height)), 0.4f, 0.0f, 0.0f, 0, 0xF, 0xF, 0xF, 2.0f, 0xF, 0x1E, 3, 0, 1, 0, 0, 0, 0, 0x80800,
                  0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  *(vu0_q *)D_L00_00222390);
    damage_record_init_level(hit, moby, 0x801, pvars->f350);
    coll_test_sphere(&trail.position, 2.0f, 0, moby, hit);
    sound_play_moby_pal(4, 0, moby);
    if (pvars->spawn_link != 0 && pvars->f320 != 0) {
        spawn_link_release_order_pal(pvars->spawn_link, moby);
    }
    spawn_link_clear_pal(moby);
    moby_unit_disable_pal(moby);
    if (pvars->f460 == 0) {
        pvars->f48B = 0;
        moby_pool_release_pal(moby);
        func_00474368(moby, 0xB, -1);
        deleted = 0;
    } else {
        moby_delete_pal(moby);
        deleted = 1;
    }
    return deleted;
}
