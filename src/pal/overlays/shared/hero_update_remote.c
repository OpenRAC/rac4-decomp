/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x30];
    void (*f30)(Hero *);
    u8 pad34[0x3C - 0x34];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
} HeroVt;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0x74 - 0x32];
    u16 f74;
};

typedef struct {
    u8 pad0[0x44];
    f32 health;
} HeroClientState;

typedef struct {
    s32 f0;
    HeroClientState *state;
} HeroClient;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x2B8 - 0x2B4];
    Hero *driver;
    Hero *passenger;
} Vehicle;

typedef struct {
    u8 pad0[0x27B];
    u8 f27B;
} Pad;

typedef struct {
    u8 pad0[0x32];
    u8 is_juggernaut;
    u8 pad33;
    s8 f34;
} MatchRules;

struct Hero {
    u8 pad0[0x14];
    HeroVt *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    f32 fB0[2];
    f32 yaw;
    u8 padBC[0x110 - 0xBC];
    vu0_q f110;
    u8 pad120[0x130 - 0x120];
    vu0_q velocity;
    u8 pad140[0x150 - 0x140];
    vu0_q f150;
    u8 pad160[0x2C8 - 0x160];
    f32 ground_height;
    f32 height_above_ground;
    u8 pad2D0[0x430 - 0x2D0];
    s16 surface_command;
    u8 pad432[0xB8C - 0x432];
    f32 fB8C;
    u8 padB90[0xC3C - 0xB90];
    f32 fC3C;
    u8 padC40[0x1848 - 0xC40];
    s32 gun_target;
    u8 pad184C[0x1DA0 - 0x184C];
    u8 ledge_hang[0x1ED0 - 0x1DA0];
    s32 found_swing_target;
    u8 pad1ED4[0x1EDE - 0x1ED4];
    u8 swing_target_found;
    u8 pad1EDF[0x1F9C - 0x1EDF];
    f32 f1F9C;
    u8 pad1FA0[0x22F0 - 0x1FA0];
    Moby *weapon_moby;
    Moby *second_weapon_moby;
    u8 pad22F8[0x2318 - 0x22F8];
    s32 weapon_id;
    u8 pad231C[0x2340 - 0x231C];
    Moby *f2340;
    u8 pad2344[0x25C0 - 0x2344];
    s16 effect_square_count;
    u8 pad25C2[0x25C4 - 0x25C2];
    f32 time_scale;
    u8 f25C8;
    u8 f25C9;
    u8 f25CA;
    u8 pad25CB;
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2660 - 0x25D8];
    u8 weapon_lowered;
    u8 pad2661;
    u8 f2662;
    u8 weapons_disabled;
    u8 pad2664[0x2666 - 0x2664];
    u8 wrench_forced;
    u8 pad2667[0x266C - 0x2667];
    u8 stowed_for_hook;
    u8 pad266D[0x2672 - 0x266D];
    u8 probes_disabled;
    u8 pad2673[0x26F0 - 0x2673];
    vu0_q position_history[32];
    u8 pad28F0[0x2C78 - 0x28F0];
    s32 position_history_index;
    s32 position_history_count;
    u8 pad2C80[0x2DDC - 0x2C80];
    s32 f2DDC;
    u8 pad2DE0[0x2E20 - 0x2DE0];
    f32 health;
    u8 pad2E24[0x2E7C - 0x2E24];
    s32 hit_weapon;
    u8 pad2E80[0x2EAC - 0x2E80];
    f32 net_hit_push[3];
    u8 pad2EB8;
    s8 f2EB9;
    u8 net_hit_flags;
    u8 pad2EBB;
    s16 f2EBC;
    u8 pad2EBE[0x2ECC - 0x2EBE];
    u8 net_hit_pending;
    u8 pad2ECD[0x2ED5 - 0x2ECD];
    s8 attacker_team;
    u8 f2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 carried_moby;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *moby;
    Vehicle *vehicle;
    u8 pad2EF8[0x2EFC - 0x2EF8];
    Pad *view_camera;
    u8 pad2F00[0x2F10 - 0x2F00];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2F28 - 0x2F18];
    HeroClient *net_player;
    u8 pad2F2C[0x2F58 - 0x2F2C];
    f32 camera_distance_squared;
    s32 camera_visibility;
    u8 pad2F60[0x2F90 - 0x2F60];
    f32 obstacle_probe_height;
    u8 pad2F94[0x2FCB - 0x2F94];
    u8 pushed;
    u8 pad2FCC[0x3A14 - 0x2FCC];
    u8 f3A14;
    u8 pad3A15[0x3A20 - 0x3A15];
    vu0_q net_target_position;
    u8 pad3A30[0x3A58 - 0x3A30];
    f32 net_target_yaw;
    u8 pad3A5C[0x3A70 - 0x3A5C];
    f32 f3A70;
};

typedef struct {
    f32 rate;
} Rate;

extern Rate seconds_per_frame_l00;
extern s32 game_frame_count_l00;
extern s32 current_level_l00;
extern MatchRules *match_rules_l00;
extern s32 is_multiplayer;
extern u8 D_L00_00220577;

extern void hero_update_hold_action(Hero *);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern void moby_flash_hit_tint(Moby *, s16 *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void hero_net_sync_weapon_unlocks(Hero *);
extern void hero_net_camera_follow_packet(Hero *);
extern void hero_update_animation(Hero *);
extern void hero_update(Hero *);
extern void vector_approach_point(vu0_q *, vu0_q *, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern void hero_apply_surface_command(Hero *);
extern void hero_find_ledge(Hero *, vu0_q *, f32 *, void *);
extern void hero_find_swingshot_target(Hero *, s32);
extern void hero_cancel_weapon_action(Hero *);
extern void hero_update_state_transitions(Hero *);
extern void hero_queued_sounds_update_mp(Hero *);
extern void hero_update_extra_effects(Hero *);
extern s32 func_00526388(Hero *);
extern void hero_update_weapon_pitch(Hero *);
extern void hero_update_head_look(Hero *);
extern void hero_update_look_turn(Hero *);
extern void hero_update_lean(Hero *);
extern void hero_update_joint_springs(Hero *);
extern void hero_remove_joint_modifiers(Hero *);
extern void hero_update_anim_layers(Hero *);
extern void hero_update_body_moby(Hero *);
extern void weapon_joint_matrices_refresh(Hero *, s32);
extern void hero_update_equipment(Hero *);
extern void hero_hide_weapons(Hero *);
extern void hero_show_weapons(Hero *);
extern void hero_update_squash_stretch(Hero *);
extern void hero_update_footsteps(Hero *);
extern void hero_update_view_camera(Hero *);
extern void moby_update_tint_level(Moby *, s16 *);
extern void func_L00_005E87A8(Moby *);
extern void hero_update_shadow(Hero *);
extern void func_005140F0(Hero *);
extern s32 hero_action_history_has(Hero *, s32, s32);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern void moby_marker_add_forward(Moby *, s32, s32);
extern s32 func_00513820(Hero *);
extern void hero_net_remote_state_sync(Hero *);
extern void moby_apply_neutral_light(Moby *);

/* Joins two pairs of lanes. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether the player is in state 0x31 with the flag of his linked object set. */
static __inline__ s64 is_held(Hero *hero, s32 state) {
    s64 held;

    if (hero->view_camera != 0) {
        held = 0;
        if (hero->view_camera->f27B != 0) {
            s32 same = hero->state == state;
            held = same;
        }
    } else {
        held = 0;
    }
    return held;
}

/* Whether a point lies outside the world. */
static __inline__ s32 is_outside(vu0_q p) {
    s32 outside = 0;

    if (vec_x(p) < 2.0f || 1021.0f < vec_x(p) || vec_y(p) < 2.0f || 1021.0f < vec_y(p) ||
        vec_z(p) < 2.0f || 1021.0f < vec_z(p)) {
        outside = 1;
    }
    return (u8)outside;
}

/* Adds a push to both velocities and slows them down. */
static __inline__ void add_push(Hero *hero, vu0_q push) {
    hero->velocity = vu0_add_xyz(hero->velocity, push);
    hero->f150 = vu0_add_xyz(hero->f150, push);
    hero->velocity = vector_limit_length(hero->velocity, seconds_per_frame_l00.rate * 3.3f * hero->time_scale);
    hero->f150 = vector_limit_length(hero->f150, seconds_per_frame_l00.rate * 3.3f * hero->time_scale);
}

/* Whether the player is alive and in a state that lets him act. */
#define CAN_ACT(h) \
    (!((h)->health <= 0.0f) && \
     (h)->state != 0x39 && \
     (h)->state != 0x68 && \
     (h)->state != 0x6A && \
     (h)->state != 0x76 && \
     (h)->state != 0x7A && \
     (h)->state != 0x7B && \
     (h)->state != 0x7E && \
     (h)->state != 0x7F && \
     (h)->state != 0x94 && \
     (h)->state != 0x99 && \
     func_00540958(h) == 0)

/* Per-frame update of a remote player: hits taken, camera, movement, animation, sounds and the marks shown for his team. */
void hero_update_remote(Hero *hero) {
    Vehicle *vehicle;
    s32 airborne;
    f32 limit, height;
    s32 team;

    hero_update_hold_action(hero);
    hero->time_scale = 1.0f;
    hero->obstacle_probe_height = -100.0f;
    height = hero->state == 0x7D ? 3.0f : 2.0f;
    hero->camera_visibility = camera_test_sphere(vu0_set_w(hero->position, vu0_w_float(height)), 400.0f, &hero->camera_distance_squared);
    if ((hero->camera_distance_squared < 350.0f && hero->f3A14 == 0x7D) || hero->camera_distance_squared < 20.0f || hero->weapon_id == 0xF) {
        hero->camera_visibility = 0;
    }
    if (hero->net_hit_pending != 0) {
        if (hero->net_hit_flags & 0x40) {
            hero->methods->f3C(hero, 0x8E, 1, 0, 1);
            hero->net_hit_pending = 0;
        } else if (hero->f2EB9 & 0xF0) {
            if (hero->hit_weapon == 4 || hero->attacker_team == (hero->f2EB9 >> 4) - 1) {
                if (hero->state != 0x16) {
                    if (!(is_held(hero, 0x31) & 0xFF)) {
                        moby_flash_hit_tint(hero->moby, &hero->f2EBC);
                        hero->methods->f3C(hero, 0x16, 1, 0, 1);
                    }
                    { f32 *by = hero->net_hit_push; add_push(hero, vu0_set_w(join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0)), vu0_w_bits(0))); }
                }
                hero->attacker_team = -1;
                hero->net_hit_pending = 0;
            }
        } else if (hero->net_hit_flags & 0x20) {
            hero->net_hit_pending = 0;
        } else {
            if (hero->state != 0x16) {
                if (!(is_held(hero, 0x31) & 0xFF)) {
                    hero->methods->f3C(hero, 0x16, 1, 0, 1);
                }
                { f32 *by = hero->net_hit_push; add_push(hero, vu0_set_w(join(vu0_load_pair(by[0], by[1]), vu0_load_pair(by[2], 0)), vu0_w_bits(0))); }
            }
            hero->net_hit_pending = 0;
        }
    }
    hero->f25C8 = 0;
    hero->f25C9 = 0;
    hero->f25CA = 0;
    hero->effect_square_count = 0;
    hero_net_sync_weapon_unlocks(hero);
    hero_net_camera_follow_packet(hero);
    hero_update_animation(hero);
    hero->methods->f30(hero);
    if (D_L00_00220577 == 0 || hero->camera_visibility >= 0 || hero->gun_target != 0 || hero->state == 1 || hero->state == 0x1D ||
        hero->state == 0x2B || (hero->player_index & 7) == (game_frame_count_l00 & 7)) {
        hero_update(hero);
    } else {
        hero->f110 = hero->position;
        hero->pushed = 0;
        hero->probes_disabled = 1;
        vector_approach_point(&hero->position, &hero->net_target_position, hero->f3A70);
        angle_approach_directed(&hero->yaw, hero->net_target_yaw, 0.17453294f, 0);
        hero_update(hero);
    }
    if (is_outside(hero->position)) {
        if (hero->position_history_count >= 2) {
            hero->position_history_count--;
            hero->position_history_index = (hero->position_history_index + 31) % 32;
        }
        hero->position = *(hero->position_history_index + hero->position_history);
    }
    hero_apply_surface_command(hero);
    hero_find_ledge(hero, &hero->position, hero->fB0, hero->ledge_hang);
    if (hero->state == 0x71 || hero->state == 0x31 || hero->state == 0x98) {
        hero->probes_disabled = 1;
    } else {
        hero->probes_disabled = 0;
    }
    limit = 1.5f;
    if (hero->surface_command == -1) {
        limit = 6.0f;
    }
    airborne = 0;
    if (hero->ground_height == 0.0f || limit < hero->height_above_ground) {
        airborne = 1;
    }
    if (hero->state_type != 0x14 && hero->state != 0x83 && hero->f2ED6 == 0 && (hero->weapon_id == 0xE || airborne)) {
        hero_find_swingshot_target(hero, airborne);
        if (hero->weapon_id != 0xE && airborne && (hero->wrench_forced == 0 || hero->carried_moby != 0) && hero->weapons_disabled == 0 &&
            hero->swing_target_found != 0) {
            hero_cancel_weapon_action(hero);
            hero->stowed_for_hook = 1;
        }
    } else {
        hero->swing_target_found = 0;
        hero->found_swing_target = 0;
    }
    hero_update_state_transitions(hero);
    hero_queued_sounds_update_mp(hero);
    if (hero->moby != 0 && hero->camera_visibility >= 0 && (hero->player_index & 7) == (game_frame_count_l00 & 7)) {
        hero_update_extra_effects(hero);
    } else if (hero->f2340 != 0 && hero->f2340->f74 != 0) {
        hero->fB8C = 0.01f;
        hero->fC3C = 0.01f;
    }
    if (hero->weapon_lowered != 0 ||
        (func_00526388(hero) && hero->moby != 0 && (hero->moby->f31 != 0 || hero->gun_target != 0)) ||
        hero->state == 1 || hero->state == 0x1D || (hero->player_index & 7) == (game_frame_count_l00 & 7)) {
        hero_update_weapon_pitch(hero);
    }
    if (hero->moby != 0 && (hero->moby->f31 != 0 || hero->gun_target != 0)) {
        hero_update_head_look(hero);
        hero_update_look_turn(hero);
    }
    hero_update_lean(hero);
    if (hero->moby != 0 && (hero->moby->f31 != 0 || hero->gun_target != 0)) {
        hero_update_joint_springs(hero);
    } else {
        hero_remove_joint_modifiers(hero);
    }
    hero_update_anim_layers(hero);
    hero_update_body_moby(hero);
    weapon_joint_matrices_refresh(hero, 0);
    hero_update_equipment(hero);
    if (hero->f2662 != 0) {
        hero_hide_weapons(hero);
    } else {
        hero_show_weapons(hero);
    }
    if (hero->moby != 0 && hero->moby->f31 != 0) {
        hero_update_squash_stretch(hero);
    }
    hero_update_footsteps(hero);
    hero_update_view_camera(hero);
    if (hero->f2EBC != 0) {
        moby_update_tint_level(hero->moby, &hero->f2EBC);
    }
    if (hero->moby != 0 && hero->moby->f31 != 0) {
        func_L00_005E87A8(hero->moby);
    }
    if (hero->moby != 0 && hero->moby->f31 != 0) {
        hero_update_shadow(hero);
    }
    if (func_00526388(hero)) {
        hero->f2DDC = 0x20;
    }
    func_005140F0(hero);
    vehicle = hero->vehicle;
    if (vehicle != 0 && (vehicle->driver == hero || vehicle->passenger == hero)) {
        hero->position = vehicle->moby->position;
    }
    if (hero->state != 0x99 && hero_action_history_has(hero, 0x99, 10) == 0) {
        HeroClient *net = hero->net_player;

        if (net != 0 && net->state != 0) {
            f32 health = net->state->health;

            hero->health = health;
            hero->f1F9C = health;
        }
    }
    if (is_multiplayer != 1 || match_rules_l00->is_juggernaut == 0) {
        if (is_multiplayer != 1 || (hero->carried_moby == 0 && CAN_ACT(hero))) {
            if (hero->vehicle == 0) {
                moby_marker_add_forward(hero->moby, 0, hero->team);
            }
        }
    } else {
        team = func_00513820(hero);
        if (hero->team != 1 && CAN_ACT(hero)) {
            if (hero->vehicle == 0) {
                moby_marker_add_forward(hero->moby, 0, team);
            }
        } else if (CAN_ACT(hero)) {
            moby_marker_add_forward(hero->moby, 1, team);
        }
    }
    hero_net_remote_state_sync(hero);
    if (current_level_l00 == 0x36 || current_level_l00 == 0x4A) {
        if (hero->moby != 0 && !(match_rules_l00->is_juggernaut != 0 && match_rules_l00->f34 != 0 && hero->team == 1)) {
            moby_apply_neutral_light(hero->moby);
            if (hero->weapon_moby != 0) {
                moby_apply_neutral_light(hero->weapon_moby);
            }
            if (hero->second_weapon_moby != 0) {
                moby_apply_neutral_light(hero->second_weapon_moby);
            }
        }
    }
}
