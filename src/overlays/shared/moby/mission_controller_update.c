#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x804];
    s32 fade;
    u8 won;
    u8 f809;
    u8 lost;
} MissionControllerVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x8B];
    MissionControllerVars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 flags;
    u8 padBF[0x41];
} Moby;

typedef struct {
    s32 world;
    s32 start;
    s32 startMoby;
    s32 end;
    s32 endMoby;
    s32 music;
    u8 chunk;
    u8 f19;
    u8 last;
} Mission;

typedef struct {
    u8 pad0000[0x39C];
    s16 fade;
    u8 pad039E[0x82];
    s16 lock;
    u8 pad0422[0x21AA];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    f32 pickup_radius;
    f32 pickup_height;
} Hero;

typedef struct {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} Entry;

typedef struct {
    Entry entries[64];
    u8 flags;
    u8 pad301[3];
} Row;

typedef struct {
    s32 f0;
    s32 (*f4)();
    s32 (*on_challenge_won)();
} MissionHookVtable;

typedef struct {
    u8 pad00[0x14];
    s32 f14;
    s32 f18;
} ChallengeDef;

typedef struct {
    s32 won;
    s32 lost;
} Score;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
} LevelChangeState;

extern u8 D_001711BD[];
extern s32 audio_group_fade_levels[];
extern LevelChangeState level_change_state;
extern Row level_progress[];
extern s16 D_00206990[];
extern Score match_win_loss_record[];
extern u8 D_0021DD2C;
extern s32 *hero_count_ptr;
extern s32 game_state;
extern s32 current_level;
extern s32 D_0021E810;
extern s32 D_0021E814;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 D_0021E8FC;
extern s32 current_mission;
extern s32 challenge_result;
extern s32 challenge_fail_count;
extern s32 mission_result_voice_handle;
u8 D_00220B61 = 0;
extern f32 camera_blend_weights[2];
extern s32 D_00222BC4;
extern s32 (*mission_fade_callback_count[2])(s32);
extern s32 mission_fade_callbacks[2];
extern s32 (*D_00222CF0[2])(s32);
extern s32 D_00222D00[2];
extern Moby *moby_array;
extern s32 message_voice_stream[2];
extern s32 D_00223808;
extern s32 current_zone_index[];
extern u32 D_00356B28[];

extern Hero *hero_pointers[];

extern s32 scene_fade_in_advance(f32);
extern s32 timer_tick(s32 *);
extern s32 challenge_pick_next(void);
extern MissionHookVtable *class_vtable_get(s32, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void music_restart_track(s32, s32, s32);
extern void music_stop_and_wait(void);
extern u32 voice_stream_play(void *, s32, s32, s32, u32);
extern void ui_player_set_mode(s32, s32);
extern void hero_respawn(Hero *);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern ChallengeDef *challenge_def_get(s32);
extern s32 challenge_id_get(s32, s32);
extern void snd_queue_command_61(s32);
extern void dh_set_default_method_getter(s32);
extern void views_set_black(void);
extern void chunk_switch(s32, s32);
extern void map_selection_begin_level(s32, s32);
extern void map_selection_cancel_level(s32, s32);
extern void func_L00_0061E868(s32);
extern void func_L00_00753168(s32);
extern void mission_controller_reset(Moby *);
extern s32 func_L01_003CC228(void);
extern s32 camera_scene_chain_is_done(s32);
extern s32 view_blend_weights_fade_out(f32);
extern Mission *mission_get_record(s32);
extern s32 mission_world_is_ready(s32);
extern s32 mission_start_load(s32);
extern void mission_world_preload_next(void);
extern s32 mission_complete(void);
extern void mission_record_completion(void);
extern s32 deferred_callback_slots_run(s32 (**)(s32), s32 *, s32);
extern s32 mission_start_scene(void);
extern s32 func_L01_00586830(void);
extern s32 func_L01_005B6C08(void *, s32, s32, s32, s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void ui_player_open_menu_page(s32, s32);
extern void func_L01_00627378(s32);
extern s32 level_asset_load_get_current(void);

/* Whether the state has just been entered; marks it as seen. */
static inline s32 enter_state(Moby *moby) {
    s32 first = (moby->flags ^ 1) & 1;

    if (first != 0) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

/* Whether a hero is out of play: dead, or in one of the states that end a life. */
#define IS_OUT(hero)                                                                                       \
    ((hero)->health <= 0.0f || (hero)->state == 0x39 || (hero)->state == 0x68 || (hero)->state == 0x6A ||  \
     (hero)->state == 0x76 || (hero)->state == 0x7A || (hero)->state == 0x7B || (hero)->state == 0x7E ||   \
     (hero)->state == 0x7F || (hero)->state == 0x94 || (hero)->state == 0x99 || func_0053F550(hero))

/* Brings every hero that is out of play back. */
static inline void revive_heroes(void) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0 && IS_OUT(hero)) {
            hero_respawn(hero);
        }
    }
}

/* Takes the controls from every hero for five frames. */
static inline void lock_heroes(void) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero->lock = 5;
        }
    }
}

/* Plays the music of a mission, if it has any. */
static inline void play_music(Mission *mission) {
    music_restart_track(mission->music == -1 ? 0 : mission->music, 1, 0x400);
}

/* Hides the menus for a player who is alone. */
static inline void close_menus(void) {
    if (multiplayer_match_mode == 0 && (u32)coop_campaign_active < 2) {
        ui_player_set_mode(0, 1);
    }
}

/* Counts a won or a lost try at a challenge that has not been finished yet. */
static inline void count_try(s32 won) {
    if ((current_level == 1 || current_level == 0x15) && current_mission >= 9 &&
        challenge_def_get(challenge_id_get(current_level, current_mission))->f18 == 0) {
        if (won) {
            match_win_loss_record[0].won++;
        } else {
            match_win_loss_record[0].lost++;
        }
    }
}

/* The word at D_00356B28 as a 64-bit number; all ones means that nothing is pending. */
static inline u64 pending_file(void) {
    return D_00356B28[0];
}

/* Whether a flag of a mission is set. */
static inline s32 is_set(s32 flags, s32 bit) {
    return (flags >> bit) & 1;
}

/* The saved progress of a world. */
static inline Row *row_of(s32 world) {
    return &level_progress[(world - 1) % 20];
}

/* The saved progress of a mission. */
static inline Entry *entry_of(s32 world, s32 index) {
    return (Entry *)((u8 *)level_progress + ((world - 1) % 20 * sizeof(Row) + index * sizeof(Entry)));
}

/* Clears the screens of both local players. */
static inline void clear_screens(void) {
    func_L00_0061E868(0);
    map_selection_begin_level(0, 0);
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
        func_L00_0061E868(1);
        map_selection_begin_level(1, 0);
    }
}

/* Updates the mission controller: picks the mission, loads its world, runs it, and fades out when it is won or lost. */
void mission_controller_update(Moby *moby) {
    MissionControllerVars *vars;
    Mission *mission;

    if (moby->state == 0) {
        mission_controller_reset(moby);
    }
    vars = moby->vars;
    mission = mission_get_record(current_mission);
    switch (moby->state) {
    case 1: {
        s32 old;

        if (enter_state(moby)) {
            views_set_black();
        }
        old = current_mission;
        if (old == -1) {
            current_mission = challenge_pick_next();
            if ((current_level == 1 || current_level == 0x15) && (current_mission == old || D_00220B61 == 0)) {
                s32 next = 0;
                s32 i;

                for (i = 0; i < 8; i++) {
                    if (is_set(entry_of(current_level, i)->flags, 1)) {
                        if (challenge_def_get(challenge_id_get(1, i))->f14 == 0) {
                            next = i;
                        }
                    }
                }
                if ((current_mission != -1 && D_00220B61 == 0 && current_mission < 8) || (current_mission == -1 && D_00220B61 != 0)) {
                    D_00220B61 = 1;
                    moby_set_state(moby, 4, -1);
                } else {
                    D_00220B61 = 0;
                    moby_set_state(moby, 5, -1);
                }
                current_mission = next;
                break;
            }
        }
        if (current_level == 1 || current_level == 0x15) {
            if (current_mission == 8) {
                D_00220B61 = 1;
            }
        }
        if (current_mission == -1) {
            revive_heroes();
            moby_set_state(moby, 3, -1);
        } else if ((current_level == 1 || current_level == 0x15) && current_mission < 8 && current_zone_index[0] == 1 && D_00220B61 == 0) {
            moby_set_state(moby, 5, -1);
        } else {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 3:
        if (game_state == 0 && D_0021E814 == -2 && D_0021DD2C == 0 && func_L01_003CC228()) {
            if (is_set(row_of(current_level)->flags, 4) && current_level != 15 && current_level != 35) {
                ui_player_open_menu_page(0, 3);
            } else {
                ui_player_open_menu_page(0, 2);
            }
        }
        break;
    case 4:
        chunk_switch(mission->chunk, mission->music);
        moby_set_state(moby, 5, -1);
        break;
    case 5:
        if (mission->world == level_asset_load_get_current()) {
            if (level_change_state.fA != 0) {
                MissionHookVtable *hook = class_vtable_get(0x208A, 0, 0x14);

                if (hook == 0) {
                    hook = class_vtable_get(0x2766, 0, 0x14);
                }
                if (hook != 0 && hook->f4 != 0) {
                    hook->f4();
                } else {
                    level_change_state.fA = 0;
                }
            } else if (mission_complete()) {
                if (mission->start != -1) {
                    play_music(mission);
                }
                func_L01_00627378(0);
                moby_set_state(moby, 7, -1);
            } else {
                moby_set_state(moby, 8, -1);
            }
        } else if (mission_world_is_ready(mission->world)) {
            moby_set_state(moby, 6, -1);
        }
        break;
    case 7:
        if (mission->start != -1 && camera_scene_chain_is_done(mission->start)) {
            close_menus();
            moby_set_state(moby, 9, -1);
        } else if (mission->startMoby != -1) {
            Moby *starter = moby_array + mission->startMoby;
            MissionHookVtable *hook = class_vtable_get(starter->kind, 0x14, 8);

            if (hook != 0 && hook->f4 != 0 && hook->f4(starter)) {
                close_menus();
                moby_set_state(moby, 9, -1);
            }
        }
        break;
    case 8:
        if (view_blend_weights_fade_out(0.1f)) {
            close_menus();
            moby_set_state(moby, 9, -1);
        }
        break;
    case 9:
        if (enter_state(moby)) {
            vars->lost = 0;
            func_L01_00627378(1);
            if (D_00206990[0] == -1) {
                play_music(mission);
            }
            func_L00_00753168(1);
        }
        if (D_001711BD[0] != 0) {
            mission_world_preload_next();
        }
        if (challenge_result == 1) {
            MissionHookVtable *hook;

            count_try(1);
            vars->won = 1;
            hook = class_vtable_get(0x2682, 0, 0x28);
            if (hook != 0 && hook->on_challenge_won != 0) {
                hook->on_challenge_won();
            }
            moby_set_state(moby, 10, -1);
        } else if (challenge_result == 2) {
            count_try(0);
            challenge_fail_count++;
            vars->won = 0;
            moby_set_state(moby, 12, -1);
        } else if (vars->lost == 0) {
            s32 out = 0;
            s32 heroes = 0;
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    heroes++;
                    if (IS_OUT(hero)) {
                        out++;
                    }
                }
            }
            if (out >= heroes) {
                count_try(0);
                vars->won = 0;
                vars->lost = 1;
            }
        }
        break;
    case 10: {
        s32 i;

        if (enter_state(moby)) {
            Hero *hero;
            s32 i;

            vars->fade = 0;
            if (mission->last != 0) {
                vars->fade = 60;
            }
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    hero->fade = vars->fade + 10;
                    hero->pickup_radius *= 10.0f;
                    hero->pickup_height *= 10.0f;
                }
            }
        }
        lock_heroes();
        D_0021E8FC = 5;
        timer_tick(&vars->fade);
        if (vars->fade != 0) {
            for (i = 0; i < hero_count_ptr[0]; i++) {
                water_start_ripple_patch(i, 2);
                camera_blend_weights[i] = fmin_asm(camera_blend_weights[i] + 0.01f, 0.8f);
            }
        }
        audio_group_fade_levels[1] = audio_group_fade_levels[0] = (f32)vars->fade * 17.066668f;
        if ((u8)deferred_callback_slots_run(mission_fade_callback_count, mission_fade_callbacks, 4) && vars->fade == 0 && D_00223808 == 0 && pending_file() == 0xFFFFFFFF) {
            if (mission_start_scene()) {
                moby_set_state(moby, 11, -1);
            } else {
                moby_set_state(moby, 13, -1);
            }
        }
        break;
    }
    case 11:
        lock_heroes();
        if (mission->end != -1 && camera_scene_chain_is_done(mission->end)) {
            moby_set_state(moby, 13, -1);
        } else if (mission->endMoby != -1) {
            Moby *ender = moby_array + mission->endMoby;
            MissionHookVtable *hook = class_vtable_get(ender->kind, 0x14, 8);

            if (hook != 0 && hook->f4 != 0 && hook->f4(ender)) {
                moby_set_state(moby, 13, -1);
            }
        }
        break;
    case 12:
        if ((u8)deferred_callback_slots_run(D_00222CF0, D_00222D00, 4)) {
            moby_set_state(moby, 13, -1);
        }
        break;
    case 13:
        if (enter_state(moby)) {
            clear_screens();
            func_L00_00753168(0);
            snd_queue_command_61(9);
            func_L01_005B6C08(message_voice_stream, 6, 0, 300, 0, 0);
            music_stop_and_wait();
            audio_group_fade_levels[1] = 0x400;
            audio_group_fade_levels[0] = 0x400;
            vars->f809 = is_set(level_progress[0].flags, 3);
            if (vars->won != 0) {
                mission_record_completion();
            }
            if (mission->last != 0) {
                if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
                    revive_heroes();
                }
                game_state_request(4, 1, 13, 0, 0);
                dh_set_default_method_getter(D_00222BC4);
                map_selection_cancel_level(0, 4);
                mission_result_voice_handle = voice_stream_play(message_voice_stream, vars->won ? 0 : 2, 6, 0, 6);
            }
        }
        if (mission->last != 0) {
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    hero->lock = 5;
                    hero->fade = 10;
                }
            }
            break;
        }
        moby_set_state(moby, 14, -1);
        /* fallthrough */
    case 14:
        if (scene_fade_in_advance(0.1f)) {
            moby_set_state(moby, 15, -1);
        }
        break;
    case 15: {
        s32 leave = 0;

        if (enter_state(moby)) {
            leave = func_L01_00586830() == 0;
            challenge_result = 0;
            if (vars->won != 0) {
                current_mission = -1;
            }
        }
        if (vars->won != 0) {
            lock_heroes();
        }
        if (game_state == 0 && (D_0021E810 == 1 || D_0021E810 == 2)) {
            leave = 1;
        }
        if (leave) {
            if (vars->won != 0) {
                moby_set_state(moby, 1, -1);
            } else {
                moby_set_state(moby, 16, -1);
            }
        }
        break;
    }
    case 16:
        if (game_state == 0 && scene_fade_in_advance(0.1f)) {
            clear_screens();
            if ((u8)mission_start_load(current_mission)) {
                moby_set_state(moby, 6, -1);
            }
        }
        break;
    }
}
