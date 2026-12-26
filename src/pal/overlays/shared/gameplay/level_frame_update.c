/* PAL version of func_L00_00676090: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 f250;
    u8 pad251[3];
    s32 f254;
    s32 f258;
    u8 pad25C[0x2C4 - 0x25C];
    s32 f2C4;
    u8 pad2C8[0x2D0 - 0x2C8];
    s32 f2D0;
    u8 pad2D4[0x1681 - 0x2D4];
    u8 f1681;
} Unk;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 pad12[3];
    u8 f15;
} LevelAssetLoad;

typedef struct {
    u8 pad0[0x4];
    void* create_request;
} Sub2F28;

typedef struct {
    u8 pad0[0x2EDC];
    u8 f2EDC;
    u8 f2EDD;
    u8 pad2EDE[0x2F00 - 0x2EDE];
    u8* f2F00;
    u8 pad2F04[0x2F28 - 0x2F04];
    Sub2F28* f2F28;
} Obj;

typedef struct {
    u8 f0[0xC0];
} StructC0;

extern s32 D_L00_0021E734;
extern s32 D_L00_0021E738;
extern s32* hero_count_ptr;
extern s32 D_0021DDB4;
extern s32 frame_counter;
extern s32 D_L00_0022242C;
extern s32 current_level;
extern Unk online_session_state_pal;
extern s32 player_progress[4];
extern s32 D_L00_0021E7B4;
extern u8 D_00171DBD[16];
extern StructC0 local_player_create_requests[];
extern u8 local_match_setup[];
extern void* match_setup_pal;
extern LevelAssetLoad level_asset_load;
extern vu0_q* particle_drift_velocity_ptr;
extern s32 split_screen_layout;
extern s32 D_0021E7B0;
extern s32 D_L00_0021E80C;
extern s32 func_L00_00676088(void);
extern Obj* local_hero_get_pal(s32);
extern void func_L00_006A9550(s32, s32);
extern void timer_tick_byte(u8*);
extern void hero_prompt_states_tick_ntsc(void);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern s32 frame_pacing_get_state(void);
extern void func_L00_005F5020(s32);
extern void scene_callbacks_reset(void);
extern void voice_headset_update(void);
extern s32 net_update(void);
extern void copy_aligned(void*, void*, s32);
extern void net_retained_client_set_ntsc(s32);
extern void net_leave_game_ntsc(void);
extern void dme_update(void);
extern void net_retained_client_clear(void);
extern void level_asset_load_update(void);
extern void moby_attached_effect_update(void);
extern void nav_graph_build_routes(void);
extern void level_count_active_records(void);
extern void moby_update_all_by_order_ntsc(void);
extern void sound_instances_update_ntsc(void);
extern void deferred_callbacks_run(void);
extern void level_flush_guber_events(void);
extern void heroes_update_all(void);
extern void particle_update_all(void);
extern void camera_update_all(void);
extern void sound_update_level(void);
extern void sound_update(void);
extern void point_lights_update(void);
extern void shadow_offset_update(void);
extern s32 func_L00_005A00F8(s32);
extern s32 ui_player_get_mode(s32);
extern s32 func_L00_0061F240(s32);
extern void gui_manager_update_sources_level(void);
extern void gui_update(s32);
extern void subtitle_update_mp(void);
extern void play_time_tick_with_pad_idle_ntsc(void);

static __inline__ s64 check(void) {
    s32 r = 0;
    if (current_level == 0 || current_level >= 0x28) {
        r = 1;
    }
    return r;
}

static __inline__ s32 min_s32(s32 a, s32 b) {
    return (a < b) ? a : b;
}

/* Runs one frame of the level: hero state, network and host migration, the game subsystems,
   sound and the GUI. */
void level_frame_update(void) {
    s32 i;
    s32 j;
    s32 k;

    if (func_L00_00676088() != 0) {
        return;
    }
    if (D_L00_0021E734 != 0 || D_L00_0021E738 != 0) {
        for (j = 0; j < *hero_count_ptr; j++) {
            Obj* obj = local_hero_get_pal(j);
            if (frame_counter >= 8 && (*(u32*)(obj->f2F00 + 0x1A4) & 0x800) && D_0021DDB4 == 0) {
                func_L00_006A9550(j, 1);
                obj->f2EDD = 0xF;
            }
            if (obj->f2EDC != 0) {
                timer_tick_byte(&obj->f2EDD);
            }
        }
    }
    hero_prompt_states_tick_ntsc();
    if (D_L00_0022242C != 0 && game_state_request(6, 1, 0, 0, 0) == 0) {
        func_L00_005F5020(frame_pacing_get_state() != 0);
        D_L00_0022242C = 0;
        return;
    }
    scene_callbacks_reset();
    if (check()) {
        voice_headset_update();
        net_update();
        if (((f32)online_session_state_pal.f2D0 > 1250.0f || online_session_state_pal.f1681 != 0) && online_session_state_pal.f258 == 0) {
            if (online_session_state_pal.f1681 != 0) {
                online_session_state_pal.f2C4 = 2;
            }
            if (online_session_state_pal.f2C4 == 2) {
                goto do_mig;
            }
            if (online_session_state_pal.f2C4 >= 3) {
                goto do_mig;
            }
            if (online_session_state_pal.f2C4 != 0) {
            do_mig:
                D_L00_0021E7B4 = 1;
                D_00171DBD[0] = 0;
                for (i = 0; i < *hero_count_ptr; i++) {
                    Obj* obj = local_hero_get_pal(i);
                    if (obj != NULL && obj->f2F28 != NULL && obj->f2F28->create_request != NULL) {
                        copy_aligned(&local_player_create_requests[i], obj->f2F28->create_request, 0xC0);
                    }
                }
                copy_aligned(local_match_setup, match_setup_pal, 0x1C4);
                match_setup_pal = local_match_setup;
                net_retained_client_set_ntsc(online_session_state_pal.f10);
                net_leave_game_ntsc();
                dme_update();
                net_retained_client_clear();
                {
                    u8* p = (u8*)&online_session_state_pal;
                    *(s32*)(p + 0x258) = 1;
                    *(u8*)(p + 0x250) = 1;
                    *(s32*)(p + 0x254) = *(s32*)(p + 0x10);
                }
                for (k = 0; k < *hero_count_ptr; k++) {
                    Obj* obj = local_hero_get_pal(k);
                    if (obj != NULL && obj->f2F28 != NULL) {
                        obj->f2F28->create_request = &local_player_create_requests[k];
                    }
                }
            }
        }
    } else {
        net_update();
        level_asset_load_update();
    }
    moby_attached_effect_update();
    nav_graph_build_routes();
    level_count_active_records();
    moby_update_all_by_order_ntsc();
    sound_instances_update_ntsc();
    deferred_callbacks_run();
    level_flush_guber_events();
    if (D_L00_0021E734 == 0 && D_0021DDB4 != 0xB && (level_asset_load.f11 == 0 || level_asset_load.f15 != 0)) {
        heroes_update_all();
    }
    particle_update_all();
    *particle_drift_velocity_ptr = 0;
    if (split_screen_layout == 0) {
        camera_update_all();
    }
    if (split_screen_layout != 0) {
        if (D_L00_0021E734 == 0 || D_0021E7B0 != 0) {
            sound_update_level();
        }
    } else {
        sound_update();
    }
    point_lights_update();
    shadow_offset_update();
    i = 1;
    player_progress[0] = min_s32(0x05F5E0FF, player_progress[0]);
    if (func_L00_005A00F8(player_progress[0]) != 0 && ui_player_get_mode(0) != 3 && func_L00_0061F240(0) != 3) {
        i = 0;
    }
    if (i != 0) {
        gui_manager_update_sources_level();
        for (i = 0; i < *hero_count_ptr; i++) {
            gui_update(i);
        }
        gui_update(4);
    }
    subtitle_update_mp();
    play_time_tick_with_pad_idle_ntsc();
    D_L00_0021E80C = (D_L00_0021E80C - 1 >= 0) ? (D_L00_0021E80C - 1) : 0;
}
