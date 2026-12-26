/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x26E4];
    u8 *inventory;
    u8 pad26E8[0x2CD0 - 0x26E8];
    vu0_q view_camera_position;
    u8 pad2CE0[0x2EF0 - 0x2CE0];
    void *moby;
} Hero;

typedef struct {
    vu0_q f0;
    u8 pad10[0x31];
    u8 f41;
    u8 pad42[0x6];
    u8 f48;
    u8 pad49[0x1B];
    Hero *owner;
    s32 f68;
} ScopedShotVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    ScopedShotVars *pvars;
    u8 padB0[0xC];
    u16 class_id;
} Moby;

typedef struct {
    vu0_q f0;
    void *source_moby;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 amount;
    s32 f20;
} DamageRecord;

extern s32 D_L00_00222390[2];
extern s32 multiplayer_match_mode;
extern s32 coll_hit_moby[];
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern s32 explosion_spawn(vu0_q, f32, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_random_in_box(f32);
extern s32 rand_int_pal(s32, s32);
extern void particle_spawn_white_streak(vu0_q *, vu0_q *, s32, f32);
extern s32 weapon_is_upgraded_pal(u8 *, s32);
extern f32 weapon_get_level_value(u8 *, s32, s32, s32);
extern s16 weapon_get_omega_mod(u8 *, s32);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);

/* The vector at an address. */
static __inline__ vu0_q get(const vu0_q *v) {
    return *v;
}

/* Adds v to the vector at d. */
static __inline__ void add(vu0_q *d, vu0_q v) {
    *d = vu0_add_xyz(*d, v);
}

/* Draws the hit flash and sparks of a shot when the spot is in view, then hands the damage record with the weapon's effect flags to the target. */
void scoped_rifle_shot_hit(Moby *moby, vu0_q *hit) {
    vu0_q push;
    vu0_q at;
    ScopedShotVars *data;
    s32 seen = 0;
    s32 i;
    s32 acc;
    f32 size;

    data = moby->pvars;
    at = *hit;
    if (camera_test_sphere(vu0_set_w(moby->position, vu0_w_const(0x3FC0)), 96.0f, 0) >= 0 || data->f48 == 1) {
        seen = 1;
    }
    if ((u8)seen) {
        explosion_spawn(get(&at), 0.13f, 0.0f, 0, 0xC, 4, 5, 5, 0, 0, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x800, 0,
                      0xF78E38, 0xF76300, 0xFF7F40, 0xFF20FF, 0xFF8F00, 0xFF6430, 0x7FFFA0FF, 0x28FF00FF,
                      0xFF6430, 0, 0, 0, *(vu0_q *)D_L00_00222390);
        push = vu0_sub_xyz(data->owner->view_camera_position, moby->position);
        size = rand_range_pal(0.1f, 0.2f);
        push = vu0_resize_at_acc(&push, size, &acc);
        for (i = 0; i < 2; i++) {
            vu0_q jitter = vector_random_in_box(0.05f);

            add(&push, jitter);
            particle_spawn_white_streak(&at, &push, (rand_int_pal(0x19, 0x28) * 5 + 2) / 6, 0.00584f);
        }
    }
    if (multiplayer_match_mode == 1) {
        return;
    }
    if ((data->f68 == 0 || data->f68 == coll_hit_moby[0]) && !weapon_is_upgraded_pal(data->owner->inventory, 5)) {
        return;
    }
    {
        DamageRecord damage;

        damage.source_moby = moby;
        damage.f14 = 0x80801;
        if (data->f41) {
            damage.f14 = 0x2080801;
        }
        damage.amount = weapon_get_level_value(data->owner->inventory, 5, 0, 1);
        damage.f20 = 1;
        damage.f0 = data->f0;
        vu0_normalize(&damage.f0);
        damage.f0 = vu0_set_w(damage.f0, vu0_w_bits(0x45AFDF66));
        damage.f18 = 3;
        damage.f19 = 2;
        damage.f1A = moby->class_id;
        if (weapon_get_omega_mod(data->owner->inventory, 5) == 3)
            damage.f14 |= 0x800000;
        if (weapon_get_omega_mod(data->owner->inventory, 5) == 7)
            damage.f14 |= 0x80;
        if (weapon_get_omega_mod(data->owner->inventory, 5) == 8)
            damage.f14 |= 0x40;
        if (weapon_get_omega_mod(data->owner->inventory, 5) == 6)
            damage.f14 |= 0x100;
        if (weapon_get_omega_mod(data->owner->inventory, 5) == 5)
            damage.f14 |= 0x400;
        coll_test_sphere(&at, 1, data->owner->moby, &damage, 2.0f);
    }
}
