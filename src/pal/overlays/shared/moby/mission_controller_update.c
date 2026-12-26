/* cflags: -ffast-math */
#include "common.h"
#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x804];
    s32 countdown;
    u8 won, previous, allDown;
} MissionControllerVars;

typedef struct {
    u8 pad0[0x20], state;
    u8 pad21[0xAC - 0x21];
    MissionControllerVars *vars;
    u8 padB0[14];
    u8 flags;
} Object;

typedef struct {
    s32 owner;
    s32 intro, introObject;
    s32 outro, outroObject;
    s32 track;
    u8 chunk, pad19, showResults;
} Mission;

typedef struct {
    u8 pad0[8];
    u8 flags;
    u8 pad9[3];
} Entry;

typedef struct {
    Entry entry[64];
    u8 flags;
    u8 pad301[3];
} Level;

typedef struct {
    u8 pad0[0x14];
    s32 hidden, complete;
} ChallengeDef;

typedef struct {
    u8 pad0[0xBC];
    s16 id;
    u8 padBE[0x42];
} Entity;

typedef struct {
    void *first;
    union {
        void (*run)(void);
        s32 (*check)(Entity *);
    } callback;
    void (*notify)(void);
} Hooks;

typedef struct {
    u8 pad0[10];
    s16 pending;
} Menu;

typedef struct {
    s32 wins, losses, other;
} Results;

typedef s32 (*Check)(s32);

extern s32 current_mission, challenge_result, challenge_fail_count;
extern s32 current_level, game_state, D_0021E894__pal, D_0021E890__pal;
u8 D_00220C11 = 0;
extern u8 D_0021DDB4, D_0017123D[];
extern Level level_progress[];
extern s32 current_zone_index[];
extern Menu level_change_state;
extern s32 D_0021E8A4, coop_campaign_active;
extern Entity *moby_array;
extern s16 D_00206A18[];
extern Results match_win_loss_record;
extern s32 D_0021E97C;
extern s32 *hero_count_ptr;
extern f32 D_00222B50__pal[2];
extern s32 audio_group_fade_levels[];
extern Check D_00222DD0__pal, D_00222DF0;
extern s32 D_00222DE0__pal, D_00222E00;
extern s32 D_00223908;
extern u32 D_00356B28[];
extern u8 D_00222EF8__pal;
extern s32 D_00222CC4;
extern u32 mission_result_voice_handle;

extern void func_L01_003CC170(void *);
extern Mission *mission_get_record(s32);
extern void views_set_black(void);
extern s32 func_0046AC80(void);
extern s32 challenge_id_get_ntsc(s32, s32);
extern void *challenge_def_get(s32);
extern void func_L01_00591BD8(u8 *, s32, s32);
extern s32 hero_vehicle_is_wrecked(void *);
extern void hero_respawn(void *);
extern s32 func_L01_003CC228(void);
extern void ui_player_open_menu_page(s32, s32);
extern void chunk_switch(s32, s32);
extern s32 level_asset_load_get_current(void);
extern void *class_vtable_get(s32, s32, s32);
extern s32 mission_complete(void);
extern void music_restart_track(s32, s32, s32);
extern void func_L01_00627378(s32);
extern s32 mission_world_is_ready(s32);
extern s32 camera_scene_chain_is_done(s32);
extern void ui_player_set_mode(s32, s32);
extern s32 view_blend_weights_fade_out(f32);
extern void func_L00_00753168(s32);
extern void func_L01_005841D0(void);
extern s32 timer_tick_pal(s32 *);
extern void water_start_ripple_patch(s32, s32);
extern s32 func_L01_005853C8(Check *, s32 *, s32);
extern s32 func_L01_00586750(void);
extern void func_L00_0061E868(s32);
extern void map_selection_begin_level(s32, s32);
extern void func_001588C8(s32);
extern s32 func_L01_005B6C08(void *, s32, s32, s32, s32, s32);
extern void music_stop_and_wait(void);
extern void mission_record_completion(void);
extern s32 game_state_request(s32, s32, s32, s32, u8 *);
extern void func_L00_00519040(s32);
extern void map_selection_cancel_level(s32, s32);
extern u32 voice_stream_play(void *, s32, s32, void *, u32);
extern s32 scene_fade_in_advance(f32);
extern s32 func_L01_00586830(void);
extern s32 mission_start_load(s32);

static inline Level *currentLevel(void)
{
    return &level_progress[(current_level - 1) % 20];
}

static inline s32 testFlag(s32 flags, s32 bit)
{
    return (flags >> bit) & 1;
}

static inline s32 entered(Object *obj)
{
    if ((obj->flags ^ 1) & 1) {
        obj->flags |= 1;
        return 1;
    }
    return 0;
}

static inline void restorePlayers(void)
{
    u8 *player;
    s32 i;
    for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
        s32 state;
        if (player && (*(f32 *)(player + 0x2E20) <= 0.0f ||
                (state = *(s32 *)(player + 0x25CC)) == 0x39 ||
                state == 0x68 || state == 0x6A || state == 0x76 ||
                state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
                state == 0x94 || state == 0x99 || hero_vehicle_is_wrecked(player)))
            hero_respawn(player);
    }
}

static inline void holdPlayers(void)
{
    u8 *player;
    s32 i;
    for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
        if (player)
            *(s16 *)(player + 0x420) = 4;
    }
}

static inline void clearViews(void)
{
    func_L00_0061E868(0);
    map_selection_begin_level(0, 0);
    if (!D_0021E8A4 && coop_campaign_active == 1) {
        func_L00_0061E868(1);
        map_selection_begin_level(1, 0);
    }
}

static inline void start(Object *obj)
{
    if (!D_0021E8A4 && (u32)coop_campaign_active < 2)
        ui_player_set_mode(0, 1);
    func_L01_00591BD8((u8 *)obj, 9, -1);
}

static inline void track(s32 id)
{
    music_restart_track(id == -1 ? 0 : id, 1, 0x400);
}

static inline ChallengeDef *lookup(s32 level, s32 mission)
{
    return challenge_def_get(challenge_id_get_ntsc(level, mission));
}

static inline void countResult(s32 won)
{
    if ((current_level == 1 || current_level == 21) && current_mission >= 9 &&
        !lookup(current_level, current_mission)->complete) {
        if (won)
            ++match_win_loss_record.wins;
        else
            ++match_win_loss_record.losses;
    }
}

static inline u64 pendingHandle(void)
{
    return D_00356B28[0];
}

void mission_controller_update(Object *obj)
{
    MissionControllerVars *v;
    Mission *mission;
    s32 i;
    Hooks *hooks;
    Entity *entity;

    if (!obj->state)
        func_L01_003CC170(obj);
    v = obj->vars;
    mission = mission_get_record(current_mission);
    switch (obj->state) {
    case 1:
        if (entered(obj))
            views_set_black();
        if (current_mission == -1) {
            current_mission = func_0046AC80();
            if ((current_level == 1 || current_level == 21) && (current_mission == -1 || !D_00220C11)) {
                s32 next = 0;
                for (i = 0; i < 8; ++i) {
                    s32 level = (current_level - 1) % 20;
                    u32 offset = level * sizeof(Level) + i * sizeof(Entry);
                    Entry *entry = (Entry *)((u8 *)level_progress + offset);
                    if (testFlag(entry->flags, 1)) {
                        if (!lookup(1, i)->hidden)
                            next = i;
                    }
                }
                if ((current_mission != -1 && !D_00220C11 && current_mission < 8) ||
                    (current_mission == -1 && D_00220C11)) {
                    D_00220C11 = 1;
                    func_L01_00591BD8((u8 *)obj, 4, -1);
                } else {
                    D_00220C11 = 0;
                    func_L01_00591BD8((u8 *)obj, 5, -1);
                }
                current_mission = next;
                break;
            }
        }
        if ((current_level == 1 || current_level == 21) && current_mission == 8)
            D_00220C11 = 1;
        if (current_mission == -1) {
            restorePlayers();
            func_L01_00591BD8((u8 *)obj, 3, -1);
        } else if ((current_level == 1 || current_level == 21) && current_mission < 8 &&
                   current_zone_index[0] == 1 && !D_00220C11) {
            func_L01_00591BD8((u8 *)obj, 5, -1);
        } else {
            func_L01_00591BD8((u8 *)obj, 4, -1);
        }
        break;

    case 3:
        if (!game_state && D_0021E894__pal == -2 && !D_0021DDB4 && func_L01_003CC228()) {
            if (testFlag(currentLevel()->flags, 4) &&
                current_level != 15 && current_level != 35)
                ui_player_open_menu_page(0, 3);
            else
                ui_player_open_menu_page(0, 2);
        }
        break;
    case 4:
        chunk_switch(mission->chunk, mission->track);
        func_L01_00591BD8((u8 *)obj, 5, -1);
        break;
    case 5:
        if (mission->owner == level_asset_load_get_current()) {
            if (level_change_state.pending) {
                hooks = class_vtable_get(0x208A, 0, 20);
                if (!hooks)
                    hooks = class_vtable_get(0x2766, 0, 20);
                if (hooks && hooks->callback.run)
                    hooks->callback.run();
                else
                    level_change_state.pending = 0;
            } else if (mission_complete()) {
                if (mission->intro != -1)
                    track(mission->track);
                func_L01_00627378(0);
                func_L01_00591BD8((u8 *)obj, 7, -1);
            } else {
                func_L01_00591BD8((u8 *)obj, 8, -1);
            }
        } else if (mission_world_is_ready(mission->owner)) {
            func_L01_00591BD8((u8 *)obj, 6, -1);
        }
        break;

    case 7:
        if (mission->intro != -1 && camera_scene_chain_is_done(mission->intro)) {
            start(obj);
        } else if (mission->introObject != -1) {
            entity = &moby_array[mission->introObject];
            hooks = class_vtable_get(entity->id, 20, 8);
            if (hooks && hooks->callback.check && hooks->callback.check(entity))
                start(obj);
        }
        break;
    case 8:
        if (view_blend_weights_fade_out(0.120000005f))
            start(obj);
        break;

    case 9:
        if (entered(obj)) {
            v->allDown = 0;
            func_L01_00627378(1);
            if (D_00206A18[0] == -1)
                track(mission->track);
            func_L00_00753168(1);
        }
        if (D_0017123D[0])
            func_L01_005841D0();
        if (challenge_result == 1) {
            countResult(1);
            v->won = 1;
            hooks = class_vtable_get(0x2682, 0, 40);
            if (hooks && hooks->notify)
                hooks->notify();
            func_L01_00591BD8((u8 *)obj, 10, -1);
        } else if (challenge_result == 2) {
            countResult(0);
            ++challenge_fail_count;
            v->won = 0;
            func_L01_00591BD8((u8 *)obj, 12, -1);
        } else {
            if (!v->allDown) {
                s32 down, total;
                u8 *player;
                s32 i;
                down = 0;
                total = 0;
                for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
                    if (player) {
                        s32 state;
                        ++total;
                        if (*(f32 *)(player + 0x2E20) <= 0.0f ||
                            (state = *(s32 *)(player + 0x25CC)) == 0x39 ||
                            state == 0x68 || state == 0x6A || state == 0x76 ||
                            state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
                            state == 0x94 || state == 0x99 || hero_vehicle_is_wrecked(player))
                            ++down;
                    }
                }
                if (down >= total) {
                    countResult(0);
                    v->won = 0;
                    v->allDown = 1;
                }
            }
        }
        break;

    case 10:
        if (entered(obj)) {
            u8 *player;
            s32 i;
            v->countdown = 0;
            if (mission->showResults)
                v->countdown = 50;
            for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
                if (player) {
                    *(s16 *)(player + 0x39C) = v->countdown + 8;
                    *(f32 *)(player + 0x2E24) *= 10.0f;
                    *(f32 *)(player + 0x2E28) *= 10.0f;
                }
            }
        }
        holdPlayers();
        D_0021E97C = 4;
        timer_tick_pal(&v->countdown);
        if (v->countdown) {
            s32 screen;
            for (screen = 0; screen < *hero_count_ptr; ++screen) {
                f32 value;
                water_start_ripple_patch(screen, 2);
                value = D_00222B50__pal[screen] + 0.012f;
                D_00222B50__pal[screen] = value < 0.8f ? value : 0.8f;
            }
        }
        audio_group_fade_levels[1] = audio_group_fade_levels[0] = (s32)(v->countdown * 20.48f);
        if ((func_L01_005853C8(&D_00222DD0__pal, &D_00222DE0__pal, 4) & 0xFF) &&
            !v->countdown && !D_00223908 && pendingHandle() == (u32)-1) {
            if (func_L01_00586750())
                func_L01_00591BD8((u8 *)obj, 11, -1);
            else
                func_L01_00591BD8((u8 *)obj, 13, -1);
        }
        break;
    case 11:
        holdPlayers();
        if (mission->outro != -1 && camera_scene_chain_is_done(mission->outro)) {
            func_L01_00591BD8((u8 *)obj, 13, -1);
        } else if (mission->outroObject != -1) {
            entity = &moby_array[mission->outroObject];
            hooks = class_vtable_get(entity->id, 20, 8);
            if (hooks && hooks->callback.check && hooks->callback.check(entity))
                func_L01_00591BD8((u8 *)obj, 13, -1);
        }
        break;
    case 12:
        if (func_L01_005853C8(&D_00222DF0, &D_00222E00, 4) & 0xFF)
            func_L01_00591BD8((u8 *)obj, 13, -1);
        break;

    case 13:
        if (entered(obj)) {
            clearViews();
            func_L00_00753168(0);
            func_001588C8(9);
            func_L01_005B6C08(&D_00222EF8__pal, 6, 0, 300, 0, 0);
            music_stop_and_wait();
            audio_group_fade_levels[0] = 0x400;
            audio_group_fade_levels[1] = 0x400;
            v->previous = testFlag(level_progress[0].flags, 3);
            if (v->won)
                mission_record_completion();
            if (mission->showResults) {
                if (!D_0021E8A4 && coop_campaign_active == 1)
                    restorePlayers();
                game_state_request(4, 1, 13, 0, NULL);
                func_L00_00519040(D_00222CC4);
                map_selection_cancel_level(0, 4);
                mission_result_voice_handle = voice_stream_play(&D_00222EF8__pal, v->won ? 0 : 2, 6, NULL, 6);
            }
        }
        if (mission->showResults) {
            u8 *player;
            s32 i;
            for (i = 0, player = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; player = hero_pointers[++i]) {
                if (player) {
                    *(s16 *)(player + 0x420) = 4;
                    *(s16 *)(player + 0x39C) = 8;
                }
            }
            break;
        }
        func_L01_00591BD8((u8 *)obj, 14, -1);
        /* fall through */
    case 14:
        if (scene_fade_in_advance(0.120000005f))
            func_L01_00591BD8((u8 *)obj, 15, -1);
        break;
    case 15: {
        s32 advance = 0;
        if (entered(obj)) {
            advance = !func_L01_00586830();
            challenge_result = 0;
            if (v->won)
                current_mission = -1;
        }
        if (v->won)
            holdPlayers();
        if (!game_state && (u32)(D_0021E890__pal - 1) <= 1)
            advance = 1;
        if (advance) {
            if (v->won)
                func_L01_00591BD8((u8 *)obj, 1, -1);
            else
                func_L01_00591BD8((u8 *)obj, 16, -1);
        }
        break;
    }
    case 16:
        if (!game_state && scene_fade_in_advance(0.120000005f)) {
            clearViews();
            if (mission_start_load(current_mission) & 0xFF)
                func_L01_00591BD8((u8 *)obj, 6, -1);
        }
        break;
    }
}
