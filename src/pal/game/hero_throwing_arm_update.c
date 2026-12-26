/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*set_state)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x38C - 0x18];
    s32 anim_layer_frames;
    u8 pad390[0x3EC - 0x390];
    f32 weapon_cooldown;
    u8 pad3F0[0x404 - 0x3F0];
    s16 f404;
    u8 pad406[0x25CC - 0x406];
    s32 state;
    u8 pad25D0[0x265A - 0x25D0];
    u8 is_firing;
    u8 pad265B[0x2665 - 0x265B];
    u8 f2665;
    u8 pad2666[0x266D - 0x2666];
    u8 is_local;
    u8 pad266E[0x26E4 - 0x266E];
    u8 *inventory;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    void *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
};

typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27;
    u8 f28;
    u8 pad29[0x32 - 0x29];
    u16 f32;
    f32 f34;
    u8 pad38[0x50 - 0x38];
} Shot;

typedef struct {
    Moby *held;
    s16 refire_frames;
    s16 f6;
    s32 f8;
    Hero *hero;
    f32 radius;
    f32 length;
    s32 f18;
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 *f20;
    s32 rumble_handle;
    s32 f28;
    u8 f2C;
    u8 f2D;
    u8 pad2E[2];
    s32 sound_handle;
    u8 pad34[0x40 - 0x34];
    vu0_q center;
    u8 pad50[0xC0 - 0x50];
    Shot shot;
} ThrowingArmVars;

/* The variables of the thing that is thrown. */
typedef struct {
    u8 pad0[0x40];
    vu0_q velocity;
    u8 pad50[0xA0 - 0x50];
    s32 fA0;
    u8 padA4[0xC2 - 0xA4];
    u16 fC2;
    u8 padC4[0x1FC - 0xC4];
    s32 f1FC;
} HeldVars;

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Model;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[2];
    u8 alpha;
    Model *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x48 - 0x38];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x70 - 0x56];
    f32 scale;
    u8 pad74[0x9C - 0x74];
    s32 f9C;
    u8 padA0[0xAC - 0xA0];
    void *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
};

typedef struct {
    u8 pad0[0x210];
    u16 weapon_use_counts[8][9];
} MatchWeaponCounts;

typedef struct {
    u8 pad0[0x4C];
    f32 refire_seconds;
} WeaponDefRate;

typedef struct {
    s16 indices[64];
} List;

extern s32 game_frame_count;
extern s32 is_online_game[1];
extern s32 D_L00_00222390[2];
extern List mine_lists[];
extern MatchWeaponCounts match_stats;
extern u8 throwing_arm_rumble_pattern[];

extern void mine_throw(vu0_q *, Moby *, vu0_q *);
extern Moby *mine_spawn(Moby *, Hero *, vu0_q *, void *, s32, u32);
extern Moby *mine_find_by_id(s32, s32);
extern void moby_spray_spinning_sparks(Moby *, vu0_q, s32, f32, f32, f32);
extern void moby_spray_stored_sparks(Moby *, vu0_q);
extern void mine_launcher_update_held_beams(Moby *);
extern void mine_launcher_beams_init(Moby *);
extern void mine_launcher_update_beams(Moby *, s32);
extern void mine_launcher_spawn_bursts(Moby *, s32, s32);
extern void mine_launcher_detonate_held(Moby *);
extern s32 moby_carry_held_object(Moby *);
extern vu0_q moby_follower_step(Moby *);
extern u8 *effect_2503_spawn(Moby *);
extern s32 rumble_start(void *, void *);
extern void rumble_stop_hero(s32, void *);
extern s32 timer_tick_short(s16 *);
extern void copy_aligned(void *, const void *, u32);
extern f32 moby_compute_anim_time(Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_below_pal(s32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_index_list_add(Moby *, s16 *, s16);
extern void sound_stop_moby_voices(Moby *, s32);
extern void sound_stop_handle(s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hero_find_moby_owner(Moby *, Hero **);
extern void hero_equip_item_mobys(Hero *, s32);
extern void hero_cancel_weapon_action(Hero *);
extern s32 hero_take_weapon_message(Hero *, s32, s32, Shot *);
extern s32 weapon_get_stat_column(u32);
extern s32 weapon_get_level_pal(u8 *, s32);
extern s32 weapon_has_ammo_pal(u8 *, s32);
extern WeaponDefRate *func_0054A290__pal(s32, s32);
extern void omega_mod_unlock(u8 *, s32, s32, s32);
extern s32 omega_mod_allows_weapon_pal(s32, s32);
extern s32 alpha_mod_installed_count(const u8 *, s32, s32);
extern s32 weapon_get_omega_mod(u8 *, s32);

/* True the first time it is asked in a state. */
static __inline__ s32 first_frame(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Goes back to the waiting pose once the pose is over. */
static __inline__ void wait_pose(Moby *moby) {
    if (moby->anim_flags & 2) {
        if (moby->anim_id != 1) {
            moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
        } else if (is_online_game[0] == 1) {
            moby->f48 = 0;
        }
    }
}

/* True if the thing in the hand is no longer there. */
#define IS_GONE(held) ((held) == 0 || (held)->f20 == 0xFE || (held)->f20 == 0xFD || (held)->class_id != 0x1099)

/* Length of a vector, in the x lane. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2], squares = vu0_mul(v, v);
    s32 acc;

    return vu0_sqrt_into(vu0_sum_acc(squares, vu0_ones(), acc), saved, squares);
}

/* Distance between two points, in the x lane. */
static __inline__ vu0_q distance_x(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(to, from);

    return vu0_sqrt(vu0_sum_xyz(vu0_mul(way, way), vu0_ones()), saved);
}

/* Four new random blinks. */
static __inline__ void start_blinks(ThrowingArmVars *vars) {
    vars->f1C = rand_below_pal(15);
    vars->f1D = rand_below_pal(15);
    vars->f1E = 0;
    vars->f1F = 0;
}

/* Sets the pause until the next throw. */
static __inline__ void start_pause(Moby *moby) {
    ThrowingArmVars *vars = moby->vars;
    f32 time = func_0054A290__pal(6, 0)->refire_seconds;
    s32 level = alpha_mod_installed_count(vars->hero->inventory, 6, 1);

    if (level != 0) {
        time *= 1.0f - level * 0.05f;
    }
    vars->refire_frames = time * 50.0f;
    vars->f6 = vars->refire_frames * 0.85f;
    vars->hero->weapon_cooldown = time;
}

/* True once a hero's pose is far enough to throw. */
static __inline__ s32 is_drawn(Moby *weapon) {
    return moby_compute_anim_time(weapon) > 17.9f;
}

/* The hand is empty and there is nothing left to throw. */
static __inline__ void wait_empty(Moby *moby, ThrowingArmVars *vars, Hero *hero) {
    Shot shot;
    s32 action = hero_take_weapon_message(hero, 0, 1, &shot);

    if (vars->refire_frames == 0 && action == 4) {
        sound_play_moby_pal(2, 0, moby);
    }
    if (vars->sound_handle != -1) {
        sound_stop_handle(vars->sound_handle);
        vars->sound_handle = -1;
    }
    wait_pose(moby);
    if (moby->f31 != 0 || (vars->held != 0 && vars->held->f31 != 0)) {
        mine_launcher_spawn_bursts(moby, 0, 0);
    }
    if (weapon_has_ammo_pal(vars->hero->inventory, 6)) {
        func_00474368(moby, 2, -1);
    }
}

/* The thing is in the hand: waits for the fire button. */
static __inline__ void wait_ready(Moby *moby, ThrowingArmVars *vars, Hero *hero) {
    Shot shot;
    s32 action, fire, special, ready;

    if (IS_GONE(vars->held)) {
        func_00474368(moby, 2, -1);
        return;
    }
    wait_pose(moby);
    if (first_frame(moby)) {
        vars->f18 = 0;
        vars->f2C = 0;
    }
    if (vars->sound_handle == -1) {
        vars->sound_handle = sound_play_moby_pal(0, 4, moby);
    }
    moby_follower_step(moby);
    fire = 0;
    action = hero_take_weapon_message(hero, 0, 1, &shot);
    if (vars->refire_frames == 0) {
        fire = action == 8;
    }
    special = vars->hero->moby->anim_id == 0xF;
    ready = 0;
    if (special) {
        ready = is_drawn(vars->hero->moby);
        if (fire) {
            vars->f2C = 1;
        }
    }
    if (fire) {
        copy_aligned(&vars->shot, &shot, 0x50);
    }
    if ((ready && vars->f2C) || (!special && fire)) {
        vars->f8 = vars->shot.f32;
        if (is_online_game[0] == 1 && hero->is_local == 0) {
            u8 level = vars->shot.f28 / 10u;

            if (level != 0 && weapon_get_omega_mod(hero->inventory, 6) != level && omega_mod_allows_weapon_pal(6, level)) {
                omega_mod_unlock(hero->inventory, level, -1, 6);
            }
        }
        if (vars->shot.f34 >= 0.0f) {
            Moby *old = mine_find_by_id(vars->shot.f26, vars->shot.f34);

            if (old != 0) {
                ((HeldVars *)old->vars)->fA0 = -1;
                old->f30 = 0xFF;
            }
        }
        func_00474368(moby, 5, -1);
    }
    if (vars->f28 != 0) {
        mine_launcher_detonate_held(moby);
        vars->f28 = 0;
    } else if (moby_carry_held_object(moby) && hero->health > 0.0f && hero->f404 <= 0.0f && moby->alpha != 0 &&
               (moby->f31 != 0 || (vars->held != 0 && vars->held->f31 != 0))) {
        mine_launcher_update_held_beams(moby);
        moby_spray_spinning_sparks(moby, vars->held->position, 1, 0.4f, 0.2f, 0.3f);
    }
}

/* Runs a hero's throwing arm: holds the thing in the hand, throws it, waits and makes a new one. */
void hero_throwing_arm_update(Moby *moby) {
    ThrowingArmVars *vars;
    Hero *hero;

    if (moby == 0) {
        return;
    }
    vars = moby->vars;
    if (moby->f20 == 0) {
        start_blinks(vars);
        vars->refire_frames = 0;
        vars->f20 = effect_2503_spawn(moby);
        vars->f28 = 0;
        vars->rumble_handle = -1;
        vars->sound_handle = -1;
        hero_find_moby_owner(moby, &vars->hero);
    }
    hero = vars->hero;
    if (hero == 0) {
        return;
    }
    timer_tick_short(&vars->refire_frames);
    if (hero->state == 1) {
        hero->methods->set_state(hero, 0x1D, 1, 0, 1);
    }
    if (hero->is_firing == 0 && vars->rumble_handle >= 0) {
        rumble_stop_hero(vars->rumble_handle, hero->f2F00);
        vars->rumble_handle = -1;
    }
    if (hero->anim_layer_frames >= 0x1A || !weapon_has_ammo_pal(hero->inventory, 6)) {
        hero_cancel_weapon_action(hero);
    }
    if (vars->hero != 0 && vars->hero->inventory != 0) {
        s32 level = weapon_get_level_pal(vars->hero->inventory, 6);

        if (level >= 0x62) {
            vars->f2D = 2;
        } else if (level >= 9) {
            vars->f2D = 1;
        }
    }
    switch (moby->f20) {
    case 0:
        mine_launcher_beams_init(moby);
        moby_joint_world_position_pal(moby, 1, &vars->center);
        func_00474368(moby, 1, -1);
    case 1:
        if (moby->anim_flags & 2) {
            if (weapon_has_ammo_pal(vars->hero->inventory, 6)) {
                hero->f2665 = 0;
                func_00474368(moby, 2, -1);
            } else {
                func_00474368(moby, 3, -1);
            }
        }
        break;
    case 3:
        wait_empty(moby, vars, hero);
        break;
    case 4:
        wait_ready(moby, vars, hero);
        break;
    case 6: {
        vu0_q at;
        s32 fresh = 0;

        if (first_frame(moby)) {
            vars->f1C = 0;
            vars->f1D = 0;
            vars->f1E = 0;
            vars->f1F = 0;
            fresh = 1;
        }
        wait_pose(moby);
        if (IS_GONE(vars->held)) {
            vars->held = 0;
        }
        if (timer_tick_short(&vars->f6)) {
            vars->held = 0;
            if (weapon_has_ammo_pal(vars->hero->inventory, 6)) {
                hero->f2665 = 0;
                func_00474368(moby, 2, -1);
            } else {
                func_00474368(moby, 3, -1);
            }
        } else {
            moby_joint_world_position_pal(moby, 0, &at);
            moby_spray_stored_sparks(moby, at);
            mine_launcher_update_beams(moby, fresh);
            mine_launcher_spawn_bursts(moby, 1, fresh);
        }
        break;
    }
    case 2:
        if (vars->held != 0) {
            if (vars->f2D != 0) {
                vars->held->alpha = 0x40;
                vars->held->scale = vars->held->class_data->f24 * 2.0f;
            }
        } else {
            vu0_q center, base, tip;
            Moby *held;
            HeldVars *held_vars;

            wait_pose(moby);
            start_blinks(vars);
            moby_joint_world_position_pal(moby, 1, &center);
            moby_joint_world_position_pal(moby, 0, &base);
            held = mine_spawn(moby, hero, &base, D_L00_00222390, game_frame_count, 0xFFFFFFFF);
            if (held == 0) {
                break;
            }
            vars->held = held;
            held->scale *= 1.5f;
            moby_joint_world_position_pal(moby, 2, &tip);
            vu0_store_x(&vars->length, length_of(vu0_sub_xyz(tip, held->position)));
            vars->radius = vu0_read_x(distance_x(base, center)) * 0.5f;
            vars->center = center;
            held_vars = held->vars;
            qzero(&held_vars->velocity);
            if (vars->f2D != 0) {
                vars->held->alpha = 0x30;
                vars->held->scale *= 2.0f;
                vars->held->mode_flags |= 0x200;
                vars->held->f36 |= 8;
                held_vars->f1FC = vars->f2D;
            }
        }
        func_00474368(moby, 4, -1);
        break;
    case 5: {
        Moby *held = vars->held;

        if (held != 0) {
            HeldVars *held_vars = held->vars;
            vu0_q velocity;

            held_vars->fC2 = vars->f8;
            moby_set_anim(moby, 2, 8, 0.0f);
            hero_equip_item_mobys(hero, -1);
            vars->rumble_handle = rumble_start(throwing_arm_rumble_pattern, hero->f2F00);
            match_stats.weapon_use_counts[vars->hero->player_index][weapon_get_stat_column(6)]++;
            sound_play_moby_pal(1, 0, moby);
            velocity = moby_follower_step(moby);
            held_vars->velocity = velocity;
            mine_throw(&held->position, held, &velocity);
            held->f9C = 1;
            start_pause(moby);
            moby_index_list_add(held, mine_lists[hero->player_index].indices, 0x3F);
            vars->held->alpha = 0xFF;
            vars->held = 0;
            func_00474368(moby, 6, -1);
        }
        break;
    }
    case 7:
        sound_stop_moby_voices(moby, 1);
        break;
    }
}
