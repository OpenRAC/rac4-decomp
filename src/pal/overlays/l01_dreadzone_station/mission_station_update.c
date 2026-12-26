/* cflags: -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q ahead;
    u8 pad20[0x10];
    vu0_q pos;
    u8 pad40[0x30];
    vu0_q turn;
} Cuboid;

typedef struct {
    Cuboid *cuboids;
} Places;

typedef struct {
    vu0_q at;
} Spot;

typedef struct {
    u8 pad00[3];
    u8 f3;
    s32 spot;
    u8 pad08[0xC];
    s32 hero_cuboid;
    s32 scene;
    s32 timer;
    f32 bob_phase;
    f32 f24;
    f32 wobble_x;
    f32 wobble_y;
    s32 f30;
    s32 f34;
    s32 f38;
    u8 pad3C[4];
    vu0_q pos;
    vu0_q turn;
    u8 joint[0x60];
} MissionStationVars;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    Class *class_;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x31];
    u8 mode;
    u8 pad68;
    u8 state_type;
    u8 pad6A[0x2E];
    s32 collision;
    u8 pad9C[0x10];
    MissionStationVars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x31];
    vu0_q turn;
} Moby;

typedef struct {
    u8 pad000[0x1A4];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q pos;
    u8 pad00B0[0x30A];
    s16 input_lock_timer;
    u8 pad03BC[0x2210];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    u8 pad2E24[0xDC];
    Pad *pad;
} Hero;

typedef struct {
    s32 kind;
    u8 pad04[0x18];
} Slot;

typedef struct {
    u8 pad0[9];
    u8 tries;
    u8 padA[2];
} Entry;

typedef struct {
    Entry entries[64];
    u8 flags;
    u8 pad301[3];
} Row;

typedef struct {
    s32 (*f0)();
    s32 (*f4)();
    s32 f8[3];
    s32 (*f14)();
} Hook;

typedef struct {
    u8 pad00[0x14];
    s32 f14;
} Info;

typedef struct {
    u8 pad00[0x1D0];
    Moby *members[4];
} Squad;

typedef struct {
    u8 on;
} Flag;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Shown;

typedef struct {
    s32 mission_index;
    s32 f4;
} CurrentMission;

extern u32 tip_seen_bits[];
extern Row level_progress[];
extern u8 D_0021DDB4;
extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern Shown D_0021DEA8;
extern s32 D_0021E894;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern Moby *D_0021EC50;
extern CurrentMission current_mission;
extern u8 D_0021EC70;
extern u8 D_00220C10;
extern u8 D_00220C11;
s32 station_dialog_answer = -1;
extern CurrentMission D_00222B70;
extern Places level_cuboids;
extern s32 D_0024AFF0[];
extern s32 current_zone_index[];
extern Hero *hero_pointers[];
extern Slot D_003B6FB8[];

extern s32 timer_tick_pal(s32 *);
extern void screen_fade_to_black(s32, s32);
extern void overlay_open_with_callback(s32, s32, void *);
extern void level_change_request(s32, s32, s32);
extern void message_reset(void);
extern s32 challenge_pick_next(void);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_wobble_pal(Moby *, f32 *, f32 *, f32, f32, f32);
extern s32 prompt_claim_pal(s32, s32, s32);
extern Squad *squad_get_pal(void);
extern void sound_stop_by_index(s32, Moby *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern Info *challenge_def_get(s32);
extern s32 challenge_id_get(s32, s32);
extern s32 func_L00_005A1078(void);
extern void views_set_black(void);
extern void chunk_switch(s32, s32);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern void recent_weapons_try_add_level(Moby *, s32, s32);
extern s32 map_show_title_text_level(s32);
extern void map_selection_cancel_level(s32, s32);
extern s32 map_selection_is_active_level(s32);
extern void ui_ranked_list_set_priority_forward(Moby *, s32, s32);
extern void func_L00_00757F50(s32);
extern s32 station_object_setup(Moby *);
extern s32 mission_station_run_transport_scene(Moby *);
extern void D_00514B48(void);
extern void D_00514B68(void);
extern void moby_exhaust_bursts_spawn(Moby *);
extern void moby_set_phase(Moby *, s32);
extern s32 moby_set_far_drawing(Moby *, f32, f32, f32);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern void water_start_ripple_patch(s32, s32);
extern void ui_player_open_menu_page(s32, s32);
extern s32 sound_voice_is_active(s32, Moby *);

/* Whether the state has just been entered; marks it as seen. */
static inline s32 enter_state(Moby *moby) {
    s32 first = (moby->flags ^ 1) & 1;

    if (first != 0) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Whether the station is shown. */
static inline u8 is_shown(Moby *moby) {
    Flag shown;

    shown.on = (moby->mode_flags & 1) == 0;
    return shown.on;
}

/* Whether a mission has been done. */
static inline u8 is_done(u32 mission) {
    return (tip_seen_bits[mission >> 5] & (1 << (mission & 0x1F))) != 0;
}

/* The saved progress of the current mission. */
static inline Entry *current_entry(void) {
    return (Entry *)(current_mission.mission_index * sizeof(Entry) + (current_level - 1) % 20 * sizeof(Row) + (u8 *)level_progress);
}

/* Whether a mission has not been tried yet. */
static inline s32 is_untried(Entry *entry) {
    return entry->tries == 0;
}

/* Whether a flag of a world is set. */
static inline s32 is_set(s32 flags, s32 bit) {
    return (flags >> bit) & 1;
}

/* A place of the level. */
static inline Cuboid *cuboid_at(s32 index) {
    return &level_cuboids.cuboids[index];
}

/* Puts every hero in front of a place, on the ground there. */
static inline void place_heroes(Cuboid *place) {
    Spot spot;
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            vu0_q *at = &spot.at;
            f32 z;

            spot.at = place->pos;
            spot.at = vu0_add_xyz(spot.at, vu0_scale_xyz(place->ahead, vu0_lit_x(2.0f)));
            z = collision_ground_height(spot.at, 0, 0, 0.5f, 32.0f);
            spot.at = vu0_set_z(spot.at, vu0_float_x(z));
            hero_teleport(hero, at, &place->turn, -1, 1, 1, 0, 1);
        }
    }
}

/* What a player's slot is for. */
static inline s32 slot_kind(s32 player) {
    Slot *slot = &D_003B6FB8[player];

    return slot->kind;
}

/* Puts every hero at a place. */
static inline void put_heroes(Cuboid *place) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero_teleport(hero, &place->pos, &place->turn, -1, 1, 1, 0, 1);
        }
    }
}

/* Keeps every hero from using the station again for a second. */
static inline void delay_heroes(void) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            water_start_ripple_patch(i, 50);
            hero->input_lock_timer = 50;
        }
    }
}

/* Hides the station and what is drawn with it. */
static inline void hide(Moby *moby) {
    D_00222B70.mission_index = 0;
    D_00222B70.f4 = 0;
    moby->f31 = 0;
    moby->mode_flags |= 1;
    moby->collision = 0;
}

/* Updates the station where missions are picked: waits for a hero to use it, starts its scenes and brings everybody back
 * to it after a mission. */
void mission_station_update(Moby *moby) {
    MissionStationVars *vars = moby->vars;

    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
    if (station_object_setup(moby)) {
        return;
    }
    switch (moby->state_type) {
    case 0:
        if (moby->state == 1 && is_shown(moby)) {
            func_00474368(moby, 8, -1);
        }
        break;
    case 1:
        if (moby->state == 1 && (moby->mode_flags & 1)) {
            if (game_frame_count < 5) {
                moby->mode_flags &= 0xFFBE;
                func_00474368(moby, 1, -1);
            } else {
                func_00474368(moby, 5, -1);
            }
        }
        break;
    }
    if (moby->state == 1 && is_shown(moby) && !sound_voice_is_active(1, moby)) {
        sound_play_moby_pal(1, 4, moby);
    } else if (moby->state != 1 || (moby->mode_flags & 1)) {
        if (sound_voice_is_active(1, moby)) {
            sound_stop_by_index(1, moby);
        }
    }
    switch (moby->state) {
    case 1: {
        Hero *hero;
        s32 i;

        if (is_shown(moby)) {
            ui_ranked_list_set_priority_forward(moby, 14, -1);
        }
        if (moby->mode_flags & 1) {
            break;
        }
        if (enter_state(moby)) {
            vars->timer = 50;
            if (is_done(0x81) && D_0021DEA8.f1 == 0) {
                D_0021DEA8.f1 = 1;
            } else if (is_done(0x7F) && D_0021DEA8.f2 == 0) {
                D_0021DEA8.f2 = 1;
            } else if (is_done(0x7A) && D_0021DEA8.f3 == 0) {
                D_0021DEA8.f3 = 1;
            }
        }
        moby_exhaust_bursts_spawn(moby);
        if (challenge_pick_next() != -1) {
            recent_weapons_try_add_level(moby, 0x11, -1);
        }
        if (timer_tick_pal(&vars->timer)) {
            if (D_0021EC70 != 0) {
                func_00474368(moby, 9, -1);
            }
            if (is_done(0x7F) && D_0021DEA8.f2 == 0) {
                D_0021DEA8.f2 = 1;
            }
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0 && !(hero->health <= 0.0f) && hero->state != 0x39 && hero->state != 0x68 && hero->state != 0x6A &&
                    hero->state != 0x76 && hero->state != 0x7A && hero->state != 0x7B && hero->state != 0x7E &&
                    hero->state != 0x7F && hero->state != 0x94 && hero->state != 0x99 && !hero_vehicle_is_wrecked(hero) &&
                    !func_L00_005A1078() && game_state == 0 && D_0021E894 == -2 &&
                    cuboid_contains_point(&hero->pos, vars->spot, 0)) {
                    prompt_claim_pal(i, 11, 0x2559);
                    if ((hero->pad->buttons & 0x10) && slot_kind(i) == 11 && game_state != 2 && hero->input_lock_timer == 0) {
                        func_00474368(moby, 3, -1);
                        break;
                    }
                }
            }
            if (moby->state == 3) {
                delay_heroes();
            }
        }
        break;
    }
    case 3:
        message_reset();
        if (is_set(level_progress[13].flags, 3)) {
            station_dialog_answer = -1;
            overlay_open_with_callback(0x329B, 5, D_00514B48);
            func_00474368(moby, 16, -1);
        } else {
            map_selection_cancel_level(0, 0);
            func_00474368(moby, 9, -1);
        }
        break;
    case 4:
        if (enter_state(moby)) {
            if (map_show_title_text_level(0) != 1) {
                map_selection_cancel_level(0, 1);
            }
            place_heroes(cuboid_at(vars->hero_cuboid));
        }
        func_00474368(moby, 1, -1);
        break;
    case 5:
    case 6:
    case 7:
        if (enter_state(moby)) {
            Cuboid *place = 0;

            if (vars->f30 != -1 && is_done(0x81) && D_0021DEA8.f1 == 0) {
                place = &level_cuboids.cuboids[vars->f30];
                D_0021DEA8.f1 = 1;
            } else if (vars->f34 != -1 && is_done(0x7F) && D_0021DEA8.f2 == 0) {
                place = &level_cuboids.cuboids[vars->f34];
                D_0021DEA8.f2 = 1;
            } else if (vars->f38 != -1 && is_done(0x7A) && D_0021DEA8.f3 == 0) {
                place = &level_cuboids.cuboids[vars->f38];
                D_0021DEA8.f3 = 1;
            }
            if (place != 0) {
                place_heroes(place);
                func_00474368(moby, 1, -1);
            } else {
                Hook *hook = class_vtable_get_pal(0xF6E, 0, 8);

                if (hook != 0 && hook->f0 != 0) {
                    vars->scene = hook->f0(0x8C, 1, 0, 0, 0, -1);
                }
            }
        } else {
            Hook *hook;

            D_00220C10 = 0;
            if (game_state == 2) {
                hide(moby);
            }
            hook = class_vtable_get_pal(0xF6E, 0x14, 8);
            if (vars->scene == 0 || (hook != 0 && hook->f4 != 0 && hook->f4(vars->scene))) {
                moby->f31 = 1;
                moby->mode_flags &= 0xFFFE;
                moby->collision = moby->class_->collision;
                func_L00_00757F50(0);
                if (moby->state == 6) {
                    func_00474368(moby, 4, -1);
                } else {
                    func_00474368(moby, 1, -1);
                }
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        if (enter_state(moby)) {
            Hook *hook = class_vtable_get_pal(0xF6E, 0, 8);

            if (hook != 0 && hook->f0 != 0) {
                if (moby->state != 10) {
                    vars->scene = hook->f0(!is_done(0x93) ? 0x93 : 0x8D, 1, 0, 0, 0, -1);
                } else {
                    vars->scene = hook->f0(0x92, 1, 0, 0, 0, -1);
                }
            }
        } else {
            Hook *hook;

            if (game_state == 2) {
                hide(moby);
            }
            hook = class_vtable_get_pal(0xF6E, 0x14, 8);
            if (vars->scene == 0 || (hook != 0 && hook->f4 != 0 && hook->f4(vars->scene))) {
                moby->f31 = 0;
                moby->mode_flags |= 1;
                moby->collision = 0;
                if (moby->state == 9) {
                    views_set_black();
                    func_L00_00757F50(0);
                    func_00474368(moby, 11, -1);
                } else if (moby->state == 10) {
                    Entry *entry = current_entry();

                    if (entry->tries < 0xFF) {
                        entry->tries++;
                    }
                    level_change_request(D_0021E8A4 == 0 && coop_campaign_active == 1 ? 0x23 : 0xF, 1, -1);
                } else {
                    func_00474368(moby, 1, -1);
                }
            }
        }
        break;
    case 11:
        if (enter_state(moby)) {
            D_00220C10 = 1;
            views_set_black();
            if (D_0021EC70 != 0) {
                Flag first;

                first.on = 0;
                func_00474368(D_0021EC50, 16, -1);
                D_0021EC70 = 0;
                if (challenge_def_get(challenge_id_get(current_level, current_mission.mission_index))->f14 == 0) {
                    first.on = is_untried(current_entry());
                }
                D_00220C11 = first.on;
                func_00474368(moby, 18, -1);
                break;
            }
            if (challenge_pick_next() != -1) {
                current_mission.f4 = 1;
                D_00220C11 = 1;
                func_00474368(moby, 18, -1);
                break;
            }
            D_00220C11 = 0;
            if (vars->f3 == 0) {
                func_00474368(moby, 14, -1);
                break;
            }
            moby_set_phase(moby, 0);
        }
        if (moby->mode == 7) {
            func_00474368(moby, 14, -1);
        }
        break;
    case 12:
        func_00474368(moby, 6, -1);
        break;
    case 13:
        if (enter_state(moby)) {
            if (vars->f3 == 0 || challenge_pick_next() != -1) {
                func_00474368(moby, 14, -1);
                break;
            }
            moby_set_phase(moby, 4);
        }
        D_0024AFF0[0] = 1;
        if (map_show_title_text_level(0)) {
            map_selection_cancel_level(0, 0);
        }
        if (moby->mode == 7) {
            func_00474368(moby, 14, -1);
        }
        break;
    case 14:
        if (enter_state(moby)) {
            ui_player_open_menu_page(0, 14);
            screen_fade_to_black(5, 0);
        }
        if (D_0021DDB4 != 0) {
            func_00474368(moby, 15, -1);
            break;
        }
        D_0024AFF0[0] = 1;
        if (map_selection_is_active_level(0) != 14 && current_mission.f4 == 0) {
            Hook *hook = class_vtable_get_pal(0x20A3, 0x10, 0x1C);
            s32 i;

            if (hook != 0 && hook->f14 != 0 && (hook->f14() || current_mission.mission_index >= 8)) {
                break;
            }
            views_set_black();
            moby->pos = vars->pos;
            moby->turn = vars->turn;
            put_heroes(cuboid_at(vars->spot));
            for (i = 0; i < 4; i++) {
                Moby *member = squad_get_pal()->members[i];

                if (member != 0) {
                    member->f31 = 1;
                    member->mode_flags &= 0xFFFC;
                }
            }
            chunk_switch(0, 0);
            if (current_zone_index[0] == 0) {
                func_00474368(moby, 12, -1);
            }
        }
        break;
    case 15:
        if (game_state == 0 && D_0021E894 == -2 && D_0021DDB4 == 0) {
            func_00474368(moby, 14, -1);
        }
        break;
    case 16:
        if (station_dialog_answer == 2) {
            overlay_open_with_callback(0x354E, 3, D_00514B68);
            func_00474368(moby, 17, -1);
        } else if (station_dialog_answer == 1) {
            map_selection_cancel_level(0, 0);
            func_00474368(moby, 9, -1);
        } else if (station_dialog_answer == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 17:
        if (station_dialog_answer == 1) {
            map_selection_cancel_level(0, 0);
            func_00474368(moby, 10, -1);
        } else if (station_dialog_answer == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 18:
        views_set_black();
        break;
    }
    if (!mission_station_run_transport_scene(moby)) {
        moby_position_sine_bob(moby, &vars->bob_phase, &vars->f24, 0.05f, 0.05235988f, vu0_lane_z(vars->pos));
        moby_wobble_pal(moby, &vars->wobble_x, &vars->wobble_y, 0.05235988f, 0.0069813174f, 0.010471976f);
    }
    joint_layer_update(moby, vars->joint, 0, 0.0001f, 0.0001f);
}
