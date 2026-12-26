/* cflags: @divpad -G16 -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x30];
    void (*f30)(Hero *);
} HeroVt;

typedef struct {
    u8 pad0[0x64];
    u8 f64;
    u8 f65;
} Moby;

typedef struct {
    u8 pad0[0x48];
    s32 held_item;
    u8 pad4C[0x94 - 0x4C];
    u8 f94[0xB8 - 0x94];
    u16 fB8;
} HeroClientState;

typedef struct {
    s32 f0;
    HeroClientState *state;
    u8 pad8[0xA99 - 8];
    u8 fA99;
} HeroClient;

typedef struct {
    u8 pad0[0x1A0];
    s32 held_buttons;
    u8 pad1A4[0x1CC - 0x1A4];
    s32 input_lock;
} Pad;

typedef struct {
    u8 pad0[0x27B];
    u8 riding_vehicle;
} Camera;

typedef struct {
    u8 pad0[0x20];
    s8 f20;
    u8 pad21[0x32 - 0x21];
    u8 is_juggernaut;
    u8 pad33;
    s8 f34;
} MatchRules;

typedef struct {
    s16 f0;
    u8 pad2[0x42];
} Weapon;

typedef struct {
    u8 pad0[0xA76];
    Weapon fA76[15];
} Inventory;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Skin;

typedef struct {
    u8 pad0[0x24];
    Skin *f24;
    u8 pad28[0x98 - 0x28];
    s32 f98;
} Model;

struct Hero {
    u8 pad0[0x14];
    HeroVt *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x2C8 - 0xC0];
    f32 ground_height;
    f32 height_above_ground;
    u8 pad2D0[0x3A2 - 0x2D0];
    s16 f3A2;
    u8 pad3A4[0x3BA - 0x3A4];
    s16 input_lock_timer;
    u8 pad3BC[0x430 - 0x3BC];
    s16 surface_command;
    u8 pad432[0x634 - 0x432];
    Model *f634;
    u8 pad638[0x1DA0 - 0x638];
    u8 ledge_hang[0x1EA8 - 0x1DA0];
    s32 grapple_target_found;
    u8 pad1EAC[0x1ED0 - 0x1EAC];
    s32 found_swing_target;
    u8 pad1ED4[0x1EDE - 0x1ED4];
    u8 swing_target_found;
    u8 pad1EDF[0x22F0 - 0x1EDF];
    Moby *weapon_moby;
    Moby *second_weapon_moby;
    u8 pad22F8[0x2318 - 0x22F8];
    s32 weapon_id;
    u8 pad231C[0x25C0 - 0x231C];
    s16 effect_square_count;
    u8 pad25C2[0x25C8 - 0x25C2];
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
    u8 pad266D[0x26E4 - 0x266D];
    Inventory *inventory;
    u8 pad26E8[0x2CA8 - 0x26E8];
    s32 aim_history[8];
    s32 aim_history_index;
    s32 aim_history_count;
    u8 pad2CD0[0x2DDC - 0x2CD0];
    s32 f2DDC;
    u8 pad2DE0[0x2E20 - 0x2DE0];
    f32 health;
    u8 pad2E24[0x2E88 - 0x2E24];
    s32 light_color_red;
    s32 light_color_green;
    s32 light_color_blue;
    u8 pad2E94[0x2ECE - 0x2E94];
    u8 crouch_throwing;
    u8 pad2ECF;
    u8 crouch_kept;
    u8 pad2ED1[0x2ED6 - 0x2ED1];
    u8 f2ED6;
    u8 pad2ED7[0x2EE8 - 0x2ED7];
    s32 carried_moby;
    u8 pad2EEC[0x2EF0 - 0x2EEC];
    Moby *moby;
    void *vehicle;
    u8 pad2EF8[0x2EFC - 0x2EF8];
    Camera *view_camera;
    Pad *f2F00;
    f32 last_position[3];
    s32 player_index;
    s32 team;
    s32 seat_state;
    s32 seat_time;
    u8 pad2F20[0x2F28 - 0x2F20];
    HeroClient *net_player;
    u8 pad2F2C[0x2F58 - 0x2F2C];
    f32 camera_distance_squared;
    s32 camera_visibility;
    u8 pad2F60[0x2F90 - 0x2F60];
    f32 obstacle_probe_height;
    u8 pad2F94[0x2FC6 - 0x2F94];
    s16 f2FC6;
    u8 pad2FC8[0x2FEA - 0x2FC8];
    u8 net_slot;
    u8 pad2FEB;
    u8 f2FEC[0x2FFC - 0x2FEC];
    s32 f2FFC[2];
    u32 sent_buttons;
    u8 pad3008[0x31CC - 0x3008];
    u8 f31CC;
    u8 packet_number;
    u8 frames_since_packet;
    u8 state_packet_countdown;
    u8 pad31D0[0x31F0 - 0x31D0];
};

/* What is sent of a player each frame: four aim words, his position in 1/64 units, flags, then the input. */
typedef struct {
    s32 aim[4];
    u64 x : 16;
    u64 y : 16;
    u64 z : 16;
    u64 number : 8;
    u64 has_state : 1;
    u64 slot : 1;
    u64 held : 2;
    u64 buttons : 4;
    u8 data[0x88];
} Packet;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x1C - 0xC];
} Request;

typedef struct {
    s32 f0;
    void (*f4)(s32, f32);
    void (*f8)(s32);
} Hook;

typedef struct {
    u8 pad0[8];
    s32 connection;
    u8 padC[0x258 - 0xC];
    s32 local_match;
    u8 pad25C[0x7F8 - 0x25C];
    u8 send_flags;
} OnlineSessionState;

typedef struct {
    s32 *players;
} Count;

typedef struct {
    MatchRules *rules;
} RulesRef;

typedef struct {
    u8 pad0[0xA8];
    u8 camera_mode[16];
} GameSettings;

extern GameSettings game_settings;
extern OnlineSessionState online_session_state_pal;
extern s32 hero_update_message_id[];
extern Count hero_count_ptr;
extern s32 game_frame_count;
extern s32 current_level;
extern RulesRef match_rules;
extern s32 is_multiplayer;
extern u32 is_offline_arena_level;
extern s32 D_0021EED4;
extern s32 D_0021F218;
f32 D_L00_00220730[4] = { 0 };
s32 hero_saved_weapon_ids[2] = { 0 };
s32 D_L00_0022074C = 0;
extern Hero *hero_by_player[];
extern Hero hero_list[];
extern Request D_003D7DC8[];

extern s32 ui_player_get_mode_level(s32);
extern void hero_record_transform_history(Hero *);
extern void hero_net_camera_pivot_delayed(Hero *);
extern void hero_update_animation(Hero *);
extern char *text_get(s32);
extern void func_L00_00621640(char *, s32);
extern s32 hero_net_is_responsive(Hero *);
extern void hero_update(Hero *);
extern void hero_apply_surface_command(Hero *);
extern void hero_find_ledge(Hero *, vu0_q *, vu0_q *, void *);
extern void hero_check_rail(Hero *);
extern void hero_find_grapple_target(Hero *);
extern void hero_find_swingshot_target(Hero *, s32);
extern void hero_cancel_weapon_action(Hero *);
extern void hero_update_state_transitions(Hero *);
extern void hero_update_target_listing(Hero *);
extern void hero_queued_sounds_update_mp(Hero *);
extern void hero_update_extra_effects(Hero *);
extern s32 func_00526388(Hero *);
extern void hero_update_weapon_pitch(Hero *);
extern void hero_update_head_look(Hero *);
extern void hero_update_look_turn(Hero *);
extern void hero_update_health_light(Hero *);
extern void hero_update_lean(Hero *);
extern void hero_update_joint_springs(Hero *);
extern void hero_update_anim_layers(Hero *);
extern void hero_update_body_moby(Hero *);
extern void weapon_joint_matrices_refresh(Hero *, s32);
extern void hero_update_equipment(Hero *);
extern void hero_trail_update(Hero *);
extern void hero_update_experience_level(Hero *);
extern void func_L00_006D55C8(Hero *);
extern void hero_hide_weapons(Hero *);
extern void hero_show_weapons(Hero *);
extern void hero_update_squash_stretch(Hero *);
extern void func_L00_006EE570(Hero *);
extern void func_L00_006EE580(Hero *);
extern void hero_update_footsteps(Hero *);
extern void hero_update_view_camera(Hero *);
extern void moby_update_volume_light(Moby *);
extern void moby_get_rgb(Moby *, s32 *, s32 *, s32 *);
extern void hero_update_state_flash(Hero *);
extern void hero_update_shadow(Hero *);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern void func_L01_005AC970(Moby *, s32, s32);
extern s32 func_00513820(Hero *);
extern void func_005140F0(Hero *);
extern s32 pad_button_remap_for_player(s32, s32);
extern s32 pad_history_serialize(u8 *, u8 *);
extern void copy_aligned(void *, const void *, u32);
extern void angles_pack_bytes(vu0_q, s32 *);
extern void dme_send_app(s32, s32, s32, s32, s32, void *);
extern void func_L00_00706A00(s32, s32);
extern void func_L00_007069E0(s32, s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern void hero_net_record_update(Hero *);
extern void hero_update_net_target(Hero *);
extern void func_L00_00703160(Inventory *, u8 *, s32);
extern f32 *moby_get_damage_vars_pal(Moby *);
extern void moby_apply_neutral_light(Moby *);

/* Joins two pairs of lanes. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether the player is in state 0x31 with the flag of his camera set. */
static __inline__ s32 is_held(Hero *hero, s32 state) {
    return hero->view_camera != 0 ? (hero->view_camera->riding_vehicle != 0 && hero->state == state) : 0;
}

/* Marks the bodies of all other players. */
static __inline__ void mark_others(Hero *hero) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (hero_by_player[i] != 0 && hero_by_player[i] != hero && hero_by_player[i]->moby != 0) {
            hero_by_player[i]->moby->f64 = 0x10;
            hero_by_player[i]->moby->f65 = 0x20;
        }
    }
}

/* Whether the player is in state 1 or 0x1D or has one of two flags set. */
static __inline__ s32 is_busy(Hero *hero) {
    return hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing != 0 || hero->crouch_kept != 0;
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

/* Per-frame update of a local player: movement, camera, animation, sounds and the marks shown for his team; it also sends
   his input and position to the other players. last is read before it is set, as on the disc: only its w is left. */
void hero_update_local(Hero *hero) {
    vu0_q sum[1];
    vu0_q last;
    s32 acc;
    s32 airborne;
    s32 team;
    s32 mode;
    s32 i;
    s32 size;
    u64 buttons;
    f32 limit;
    Hook *hook;

    mark_others(hero);
    hero->obstacle_probe_height = -100.0f;
    hero->camera_visibility = 1;
    hero->camera_distance_squared = 1.0f;
    if (ui_player_get_mode_level(hero->net_slot) == 2) {
        hero->f2F00->input_lock = 2;
    }
    last = vu0_set_xyz(last, join(vu0_load_pair(hero->last_position[0], hero->last_position[1]), vu0_load_pair(hero->last_position[2], 0)));
    sum[0] = vu0_sum_acc(vu0_square(vu0_sub_xyz(last, hero->position)), vu0_ones(), acc);
    if (100.0f < vu0_read_x(sum[0])) {
        hero->position = last;
    }
    hero_record_transform_history(hero);
    hero_net_camera_pivot_delayed(hero);
    hero->f25C8 = 0;
    hero->f25C9 = 0;
    hero->f25CA = 0;
    hero->effect_square_count = 0;
    if (hero->health < 0.0f) {
        hero->health = 0.0f;
    }
    hero_update_animation(hero);
    if (D_0021EED4 != 0) {
        func_L00_00621640(text_get(0x1280), 5);
    } else if (hero_net_is_responsive(hero) == 0) {
        hero->f2F00->input_lock = 1;
        hero->input_lock_timer = 2;
        D_003D7DC8[hero->player_index].f0 = 5;
        D_003D7DC8[hero->player_index].f8 = 2;
        func_L00_00621640(text_get(0x18D2), 5);
    }
    if (hero->f2ED6 != 0) {
        hero->f2F00->input_lock = 1;
        hero->input_lock_timer = 2;
        hero->f2662 = 2;
        D_003D7DC8[hero->player_index].f0 = 5;
        D_003D7DC8[hero->player_index].f8 = 2;
    }
    hero->methods->f30(hero);
    hero_update(hero);
    hero_apply_surface_command(hero);
    hero_find_ledge(hero, &hero->position, &hero->rotation, hero->ledge_hang);
    if (is_multiplayer != 1) {
        hero_check_rail(hero);
        hero_find_grapple_target(hero);
    }
    if (current_level == 0x2E || current_level == 0x42) {
        limit = 3.6000001f;
        if (hero->surface_command == -1) {
            limit = 6.0f;
        }
    } else {
        limit = 2.4f;
        if (hero->surface_command == -1) {
            limit = 6.0f;
        }
    }
    if (current_level == 2 && D_0021F218 == 1) {
        limit = 4.0f;
    }
    airborne = 0;
    if (hero->ground_height == 0.0f || limit < hero->height_above_ground) {
        airborne = 1;
    }
    if (hero->state_type != 0x14 && hero->state != 0x83 && hero->f2ED6 == 0 && (hero->weapon_id == 0xE || airborne)) {
        hero_find_swingshot_target(hero, airborne);
        if (hero->weapon_id != 0xE && airborne && (hero->wrench_forced == 0 || hero->carried_moby != 0) && hero->weapons_disabled == 0 &&
            (hero->swing_target_found != 0 || hero->grapple_target_found != 0)) {
            hero_cancel_weapon_action(hero);
            hero->stowed_for_hook = 1;
        }
    } else {
        hero->swing_target_found = 0;
        hero->found_swing_target = 0;
    }
    hero_update_state_transitions(hero);
    if (is_multiplayer == 0) {
        hero_update_target_listing(hero);
    }
    hero_queued_sounds_update_mp(hero);
    hero_update_extra_effects(hero);
    if (hero->weapon_lowered != 0 || func_00526388(hero) || hero->state == 1 || hero->state == 0x1D ||
        (hero->player_index & 7) == (game_frame_count & 7)) {
        hero_update_weapon_pitch(hero);
    }
    hero_update_head_look(hero);
    hero_update_look_turn(hero);
    hero_update_health_light(hero);
    hero_update_lean(hero);
    hero_update_joint_springs(hero);
    hero_update_anim_layers(hero);
    hero_update_body_moby(hero);
    weapon_joint_matrices_refresh(hero, 0);
    hero_update_equipment(hero);
    if (is_multiplayer == 0 && is_offline_arena_level < 2) {
        hero_saved_weapon_ids[hero->net_slot] = hero->weapon_id;
    }
    if (is_multiplayer == 0) {
        hero_trail_update(hero);
    }
    hero_update_experience_level(hero);
    func_L00_006D55C8(hero);
    mode = func_00526388(hero);
    if (hero->f2662 != 0 || (mode == 2 && hero->state_type != 0x14) || (mode == 1 && (is_busy(hero) & 0xFF)) || hero->f3A2 != 0) {
        hero_hide_weapons(hero);
    } else {
        hero_show_weapons(hero);
    }
    hero_update_squash_stretch(hero);
    func_L00_006EE570(hero);
    func_L00_006EE580(hero);
    hero_update_footsteps(hero);
    hero_update_view_camera(hero);
    if ((hero->player_index & 3) == (game_frame_count & 3)) {
        moby_update_volume_light(hero->moby);
        moby_get_rgb(hero->moby, &hero->light_color_red, &hero->light_color_green, &hero->light_color_blue);
    }
    hero_update_state_flash(hero);
    if (hero->state_type != 0xF) {
        hero_update_shadow(hero);
    }
    if (func_00526388(hero) && hero->f2DDC != 4 && hero->f2DDC != 0x51) {
        hero->f2DDC = 0x20;
    } else if (hero->f2DDC == 0x20) {
        hero->f2DDC = 0;
    }
    if (is_multiplayer != 1 || match_rules.rules->is_juggernaut == 0) {
        if (is_multiplayer != 1 || (hero->carried_moby == 0 && CAN_ACT(hero))) {
            if (hero->vehicle == 0) {
                func_L01_005AC970(hero->moby, 0, hero->team);
            }
        }
    } else {
        team = func_00513820(hero);
        if (hero->team != 1) {
            if (hero->vehicle == 0 && CAN_ACT(hero)) {
                func_L01_005AC970(hero->moby, 0, team);
            }
        } else if (CAN_ACT(hero)) {
            func_L01_005AC970(hero->moby, 1, team);
        }
    }
    func_005140F0(hero);
    if (hero->player_index == 0 && hero->f31CC < 5) {
        if ((hero->f2F00->held_buttons & pad_button_remap_for_player(0x40, 0)) == 0 || hero->f31CC != 0) {
            hero->f31CC++;
        }
    } else {
        Packet packet;

        if (D_L00_0022074C++ > 600) {
            D_L00_0022074C = 0;
        }
        size = pad_history_serialize(hero->f2FEC, packet.data);
        if (size != 0) {
            packet.slot = hero->net_slot;
            packet.held = 0;
            if (hero->state == 0x31 && !(is_held(hero, 0x31) & 0xFF)) {
                packet.held = 1;
                copy_aligned(&packet, hero->f2FFC, 8);
            } else {
                s32 k;

                for (k = 0; k < 4; k++) {
                    s32 entry = (hero->aim_history_index - (4 - k) + 8) % 8;

                    if (hero->aim_history_count - 1 < entry) {
                        entry = 0;
                    }
                    packet.aim[k] = hero->aim_history[entry];
                }
            }
            packet.x = (s32)(vec_x(hero->position) * 64.0f + 0.5f);
            packet.y = (s32)(vec_y(hero->position) * 64.0f + 0.5f);
            packet.z = (s32)(vec_z(hero->position) * 64.0f + 0.5f);
            if (--hero->state_packet_countdown == 0) {
                s32 angles;

                hero->state_packet_countdown = 5;
                angles_pack_bytes(hero->rotation, &angles);
                copy_aligned(&packet.data[size], &angles, 4);
                size += 4;
                packet.data[size++] = hero->state;
                copy_aligned(&packet.data[size], &hero->position, 12);
                size += 12;
                packet.has_state = 1;
            } else {
                packet.has_state = 0;
            }
            buttons = hero->sent_buttons;
            packet.number = hero->packet_number++;
            packet.buttons = (u8)buttons;
            hero->frames_since_packet = 0;
            if (online_session_state_pal.local_match == 0) {
                dme_send_app(online_session_state_pal.send_flags, online_session_state_pal.connection, -1, hero_update_message_id[0], size + 0x18, &packet);
            }
        } else {
            hero->frames_since_packet++;
        }
    }
    hero->net_player->fA99 = hero->frames_since_packet;
    hero->f2FC6 = hero->frames_since_packet + (hero->packet_number << 2);
    for (i = 0; i < *hero_count_ptr.players; i++) {
        if (&hero_list[i] == hero) {
            break;
        }
    }
    if (i < *hero_count_ptr.players) {
        if (hero->state_type == 0x14) {
            func_L00_00706A00(i, 1);
            func_L00_007069E0(i, 1);
        } else {
            func_L00_00706A00(i, 0);
            func_L00_007069E0(i, 0);
        }
    }
    if (is_multiplayer == 1) {
        hook = class_vtable_get_pal(0x1AFC, 0, 0xC);
        if (hook != 0 && hook->f4 != 0 && hook->f8 != 0) {
            for (i = 0; i < *hero_count_ptr.players; i++) {
                if (0.0f < D_L00_00220730[i]) {
                    D_L00_00220730[i] -= 0.03f;
                    if (D_L00_00220730[i] <= 0.0f) {
                        hook->f8(i);
                        D_L00_00220730[i] = 0.0f;
                    } else {
                        hook->f4(i, D_L00_00220730[i]);
                    }
                }
            }
        }
    }
    if (hero->net_player != 0 && is_multiplayer == 1) {
        hero_net_record_update(hero);
        hero->net_player->state->held_item = hero->weapon_id;
        hero_update_net_target(hero);
        hero->net_player->state->fB8 = 0;
        if (match_rules.rules->f20 != 0) {
            hero->net_player->state->fB8 = 0x9FFD;
        } else {
            Inventory *items = hero->inventory;
            HeroClientState *state = hero->net_player->state;

            if (items->fA76[1].f0 != 0) {
                state->fB8 |= 4;
            }
            if (items->fA76[2].f0 != 0) {
                state->fB8 |= 8;
            }
            if (items->fA76[3].f0 != 0) {
                state->fB8 |= 0x10;
            }
            if (items->fA76[4].f0 != 0) {
                state->fB8 |= 0x20;
            }
            if (items->fA76[5].f0 != 0) {
                state->fB8 |= 0x40;
            }
            if (items->fA76[6].f0 != 0) {
                state->fB8 |= 0x80;
            }
            if (items->fA76[7].f0 != 0) {
                state->fB8 |= 0x100;
            }
            if (items->fA76[14].f0 != 0) {
                state->fB8 |= 0x8000;
            }
        }
        func_L00_00703160(hero->inventory, hero->net_player->state->f94, 0x20);
    }
    if (hero->f2662 == 0 && game_settings.camera_mode[hero->player_index] == 2 && hero->state != 0x99 && hero->state != 0x31) {
        hero->f634->f98 = hero->f634->f24->f10;
    }
    if (++hero->seat_time > 100) {
        s32 kind = hero->seat_state;

        if (kind == 1 || kind == 3 || kind == 4 || kind == 2) {
            if (kind == 3) {
                hero->seat_state = 5;
            } else if (kind == 4) {
                hero->seat_state = 6;
            } else {
                hero->seat_state = 0;
            }
        }
    }
    {
        vu0_q place = hero->position;

        hero->last_position[0] = vec_x(place);
        hero->last_position[1] = vec_y(place);
        hero->last_position[2] = vec_z(place);
    }
    *moby_get_damage_vars_pal(hero->moby) = hero->health;
    if (current_level == 0x36 || current_level == 0x4A) {
        if (hero->moby != 0 && !(match_rules.rules->is_juggernaut != 0 && match_rules.rules->f34 != 0 && hero->team == 1)) {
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
