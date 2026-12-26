/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC];
    u8 hit_slot;
    u8 pad2D[0x8B];
    Moby *parent;
    s16 class_id;
};

typedef struct {
    u8 pad0[0x20];
    Moby *source;
    s32 flags;
    u8 pad28[0x18];
} Hit;

typedef struct {
    u8 pad0[0x26];
    s16 duration_frames;
    u8 pad28[4];
    f32 total_damage;
    u8 pad30[8];
} WeaponData;

typedef struct {
    s32 f0, f4;
} Load;

typedef struct {
    u8 pad0[0x150];
    vu0_q f150;
    u8 pad160[0x23C];
    s16 f39C;
    u8 pad39E[0x3C];
    s16 hit_pause_timer;
    u8 pad3DC[0x38];
    s16 poison_timer;
    s16 slow_timer;
    u8 pad418[2];
    s16 spark_timer;
    u8 pad41C[0x16C4];
    s32 view_mode;
    u8 pad1AE4[0xAE8];
    s32 state;
    u8 pad25D0[0x82C];
    Moby *poison_source;
    u8 pad2E00[4];
    u8 poison_hit_pending;
    u8 pad2E05[0xEB];
    Moby *moby;
    u8 pad2EF4[0xCC];
    f32 speed_scale;
} Hero;

extern s32 game_frame_count;
extern s32 is_online_game;
extern s32 D_0021EE58;
s32 D_00220C58 = 1;
extern s32 D_221280[2];
extern Hit damage_queue[];
extern u8 *particle_texture_lists[];

extern s32 timer_tick_short(s16 *);
extern void moby_spawn_floating_sparks(void *, Moby *, vu0_q, s32, f32);
extern void moby_emit_drifting_volume_particles(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void moby_damage_queue_hit_pal(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern Load *moby_get_damage_vars_pal(Moby *);
extern void moby_set_tint(Moby *, s32, s32, s32);
extern void moby_clear_tint_pal(Moby *, void *);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern u8 *particle_spawn_falling_puff_pal(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 hero_record_attacker(Hero *, Moby *, s32);
extern WeaponData *omega_mod_def_get(s32);

/* The last object up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->parent) == 0 ? m
         : (p2 = p1->parent) == 0 ? p1
         : (p3 = p2->parent) == 0 ? p2
         : (p4 = p3->parent) == 0 ? p3
         : (p5 = p4->parent) == 0 ? p4
         : (p6 = p5->parent) == 0 ? p5
         : (p7 = p6->parent) == 0 ? p6
         : (p8 = p7->parent) == 0 ? p7 : p8;
}

/* Runs the hero's burning and shock timers with their sparks and damage, then starts the short pause after a hit. */
void hero_update_status_effects(Hero *hero) {
    WeaponData data;
    s32 forced;
    s32 can_pause;
    Moby *attacker_root;

    if (!timer_tick_short(&hero->spark_timer)) {
        moby_emit_drifting_volume_particles(D_221280, hero->moby, 0, 0xFFFF, 0xFF204080, 2, 3, 1.0f);
    }
    if (hero->slow_timer > 0.0f) {
        if (!timer_tick_short(&hero->slow_timer)) {
            hero->speed_scale = 0.65f;
            data = *omega_mod_def_get(3);
            moby_set_tint(hero->moby, 5, 0x80804000, 0);
            moby_spawn_floating_sparks(D_221280, hero->moby, hero->f150, 0xFFFF, 1.0f);
        } else {
            hero->speed_scale = 1.0f;
            moby_clear_tint_pal(hero->moby, 0);
        }
    }
    if (!timer_tick_short(&hero->poison_timer)) {
        f32 damage = 0.0f;
        Load *load;

        data = *omega_mod_def_get(7);
        load = moby_get_damage_vars_pal(hero->moby);
        if (load != 0) {
            damage = load->f4 * data.total_damage / (data.duration_frames / ((30.0f * 5.0f + 2.0f) / 6.0f) - 1.0f);
        }
        if (((s32)hero->moby + game_frame_count) % 17 == 0) {
            vu0_q speed, spot;
            vu0_q reach = vu0_const_x(0x41200000);
            Moby *moby;
            u8 *spark;
            s32 i, k;

            moby_set_tint(hero->moby, 1, 0x80308010, 0);
            moby_damage_queue_hit_pal(hero->moby, hero->poison_source, 0xA01, hero->moby->position, 0, damage);
            moby = hero->moby;
            hero->poison_hit_pending = 1;
            spot = moby_get_random_surface_point(moby, -1);
            for (i = 47; i >= 0; i--) {
                vector_random_speed_pal(&speed, 0.05f, 0.075f);
                spot = vu0_add_xyz(vu0_scale_xyz(speed, reach), moby->position);
                spark = particle_spawn_falling_puff_pal(&spot, &speed, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x5A182, rand_int_pal(-1, -3), 0x70, 0,
                                      105000.0f, 210000.0f, 0.0024f, 0);
                if (spark != 0) {
                    spark[3] = rand_below_pal(2) ? 0x48 : 0x44;
                    spark[2] = particle_texture_lists[23][0];
                }
            }
            for (k = 47; k >= 0; k--) {
                vector_random_speed_pal(&speed, 0.015f, 0.06f);
                spot = vu0_add_xyz(vu0_scale_xyz(speed, reach), moby->position);
                spark = particle_spawn_falling_puff_pal(&spot, &speed, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x5A182, rand_int_pal(-1, -3), 0x40, 0,
                                      81900.0f, 58800.0f, 0.0024f, 0);
                if (spark != 0) {
                    spark[3] = rand_below_pal(2) ? 0x48 : 0x44;
                    spark[2] = particle_texture_lists[105][0];
                }
            }
        }
    }
    if (hero->moby->hit_slot != 0xFF) {
        forced = (&damage_queue[0] + hero->moby->hit_slot)->flags >> 3;
        forced &= 1;
    } else {
        forced = 0;
    }
    if (D_00220C58) {
        if (hero->moby->hit_slot == 0xFF) {
            return;
        }
        if (!hero_record_attacker(hero, (&damage_queue[0] + hero->moby->hit_slot)->source, forced) && !forced) {
            return;
        }
    }
    if (hero->moby->hit_slot == 0xFF) {
        return;
    }
    if ((hero->state == 1 || hero->state == 0x1D || hero->view_mode == 2) && !forced && !hero->f39C) {
        can_pause = 1;
        if (is_online_game == 0 && D_0021EE58 == 1) {
            attacker_root = root_of((&damage_queue[hero->moby->hit_slot])->source);
            if (attacker_root != 0 && attacker_root->class_id == 0x23F7) {
                can_pause = 0;
            }
        }
        if (can_pause && !hero->hit_pause_timer) {
            hero->hit_pause_timer = 0xF;
        }
    }
}
