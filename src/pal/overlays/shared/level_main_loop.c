/* cflags: @divpad */
/* PAL counterpart of func_L00_00594458. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 bank0_id;
    s32 bank0_buffer;
    u8 _p8[0x20 - 8];
    s32 bank1_id;
    s32 bank1_buffer;
    u8 _p28[0x40 - 0x28];
    s32 bank2_id;
    u8 _p44[0x58 - 0x44];
    s32 bank3_id;
    u8 _p5C[0x70 - 0x5C];
    s32 bank4_id;
} StreamedBankState;

typedef struct {
    u8 _p0[0xAC];
    s32 top_ptr;
    s32 streamed_bank0_buffer;
    s32 streamed_bank1_buffer;
} MemoryLayout;

typedef struct {
    u8 _p0[0x12];
    s16 wanted_bank0_id;
    u8 _p14[0x34 - 0x14];
    s16 wanted_bank1_id;
} PlayerProgress;

typedef struct {
    u8 _p0[8];
    s16 f8;
    s16 fA;
} LevelChangeState;

typedef struct {
    u8 _p0[0x300];
    u8 f300;
    u8 _p301[3];
} Progress;

typedef struct {
    u8 _p0[8];
    s32 connection;
    u8 _pC[0x20 - 0xC];
    s32 local_hero_count;
    u8 _p24[0x218 - 0x24];
    s32 server_time;
    u8 _p21C[0x250 - 0x21C];
    u8 is_host;
    u8 _p251[3];
    s32 host_client_id;
    s32 local_match;
    s32 f25C;
    u8 _p260[0x6C9 - 0x260];
    u8 client_slots[0x7CC - 0x6C9];
    s32 slot_ready_times[10];
    s32 last_clock_change_time;
    u8 send_flags;
} OnlineSessionState;

typedef struct {
    u8 _p0[0x104];
    u8 slot_client_ids[10];
    u8 slot_states[10];
    u8 _p118[0x19C - 0x118];
    s32 f19C;
    u8 _p1A0[6];
    u8 player_count;
} MatchSetup;

typedef struct {
    u8 _p0[8];
    s16 f8;
    s16 fA;
    u8 _pC[2];
    s16 fE;
    u8 _p10[0xAD0 - 0x10];
} Slot;

typedef struct {
    s32 client_id;
    s32 f4;
} HeroClient;

typedef struct {
    u8 _p0[0x2F10];
    s32 player_index;
    u8 _p2F14[0x2F28 - 0x2F14];
    HeroClient *net_player;
    u8 _p2F2C[0x31F0 - 0x2F2C];
} Hero;

typedef struct {
    u8 _p0[0x468];
    s32 f468;
    u8 _p46C[4];
} Camera;

typedef struct {
    u8 _p0[0x18];
    s32 f18;
} Session;

typedef struct {
    u8 _p0[0x11];
    u8 f11;
} LevelAssetLoad;

typedef struct {
    s32 player_index;
    u8 _p4[2];
    u8 slot_state;
    u8 _p7[0x19];
} Ready;

extern u8 D_001170D0[];
extern LevelAssetLoad level_asset_load;
extern PlayerProgress player_progress;
extern s32 game_settings[];
extern u8 wanted_streamed_texture_bank[];
extern OnlineSessionState online_session_state_pal;
extern LevelChangeState level_change_state;
extern StreamedBankState streamed_bank_state_full;
extern Progress level_progress[];
extern u64 elapsed_timer_ticks;
extern s32 mp_room_slot_message_type;
extern s32 requested_third_texture_bank;
extern s32 requested_second_texture_bank;
extern s32 D_0021DE1C;
extern s32 current_view;
extern s32 D_0021DE28;
extern s32 *hero_count_ptr;
extern s32 *bot_count_ptr;
extern s32 game_state;
extern s32 current_level;
extern u8 D_0021DEA0;
extern s32 progressive_scan;
extern s32 frontend_return_screen;
extern s32 font_current;
extern MatchSetup *match_setup_pal;
s32 frame_pacing_state = 0;
s32 frame_pacing_state_frames = 0;
u8 match_ready_report_sent = 0;
s32 D_0021E268 = 1500;
extern u8 leave_level_fade_done;
extern s32 level_loop_exit_requested;
extern s32 D_L00_0021E720;
extern s32 queued_game_state;
extern s32 D_L00_0021E738;
extern s32 split_screen_layout;
extern s32 pending_split_screen_layout;
extern s32 previous_split_screen_layout;
extern s32 D_L00_0021E734;
extern u8 input_idle_timeout_reached_full;
extern s32 D_0021ECE0;
s32 D_00222184 = 0;
s32 D_00222188 = 0;
extern s32 D_L00_0022228C;
extern f32 view_black_fade_l00[2];
extern f32 split_screen_fade_view2[2];
extern s32 D_L00_002223C0;
extern s32 frame_counter;
extern f32 D_L00_002223C8;
extern s32 chunk_switched;
extern MatchSetup match_setup_storage;
extern Camera D_L00_0022CB80[];
extern MemoryLayout level_asset_pointers_l00;
extern Hero *D_L00_00343E78[];
extern Session D_L00_00346950;
extern Hero D_L00_00346BE0[];
extern Slot net_player_records[];
extern s32 sce_gs_sync_v(s32);
extern s32 snd_dispatch_callbacks_ntsc(void);
extern void func_00159120(void);
extern s32 net_update(void);
extern void net_set_player_join_callback_pal(void *);
extern void voice_headset_update(void);
extern void camera_update_all(void);
extern void gs_reset_display_registers(void);
extern void screen_fade_to_black(s32, s32);
extern s32 timer_tick_pal(s32 *);
extern void font_register_default_fonts(void);
extern void font_select(s32);
extern void font_draw_string(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
extern void video_reset_mode(void);
extern void gfx_init_display(s32, s32, s32, s32, s32, s32);
extern void gfx_put_draw_env_pal(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_frame_composite(s32);
extern void overlay_update(void);
extern const char *text_get(s32);
extern void level_extra_buffer_alloc(void);
extern void level_extra_buffer_free(void);
extern s32 func_004628C0(s32);
extern void func_004629A0(s32);
extern void func_00462A80(s32);
extern void memcard_screen_update(void);
extern void hud_image_buffer_poison(void);
extern s32 gui_init(void);
extern void memcard_update(void);
extern void joint_pool_compact(void);
extern void game_state_apply_pending(void);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern s32 game_state_get_stacked(void);
extern void func_00489F10(s32);
extern void func_00489F30__pal(void);
extern void pad_update_all(void);
extern void gui_show_page_pal(s32);
extern void card_screen_update(void);
extern void sound_update(void);
extern void level_scene_shutdown(void);
extern void func_L00_006704C8(void);
extern void movie_play_sequence(s32, s32, s32, s32, s32, s32);
extern void vif0_send_chain_once(u8 *);
extern void dma_buffer_reset(void);
extern void packet_buffer_swap(void);
extern void packet_buffer_send(void);
extern void packet_wait_flags(s32);
extern s32 level_is_current_21_to_35(void);
extern s32 dme_send_app(s32, s32, s32, s32, s32, void *);
extern void staging_buffer_pool_reset(void);
extern void split_screen_load_images(void);
extern void split_screen_draw_borders_ntsc(void);
extern void level_bss_clear(void);
extern void func_L00_005956D0(void);
extern void save_indicator_update(void);
extern void frame_end_pace_and_flip(void);
extern void frame_end_scripted_scene(void);
extern void level_reload_and_resume(s32);
extern void split_screen_main_loop(void);
extern void moby_update_step_mp(void);
extern void credits_update_forward(void);
extern void text_screen_draw_forward(void);
extern void rumble_clear_all(void);
extern void pads_rumble_update(void);
extern void func_L00_005AB748(void);
extern void func_L00_005AF528(void);
extern void func_L00_005AF550(void);
extern void func_L00_005AF578(void);
extern void frame_draw_main_views(void);
extern void frame_draw_blacked_out(void);
extern void frame_draw_fade_to_black_ntsc(void);
extern void letterbox_draw_ntsc(void);
extern void depth_probes_run(void);
extern void views_set_black_ntsc(void);
extern void screen_spinner_draw(void);
extern void level_systems_reset_ntsc(void);
extern void menu_texture_bank_load_ntsc(s32, s32);
extern void level_load_and_start(s32, s32);
extern void memcard_summary_set_difficulty(void);
extern void func_L00_005E0ED0(void);
extern void block_list_merge_free_ntsc(void);
extern void func_L00_005F5028(void);
extern void music_play_random_in_range_ntsc(s32, s32, s32);
extern void play_time_tick(void);
extern void func_L00_0061E1B0(void);
extern void gui_manager_run_deferred_calls_level(void);
extern void gui_manager_run_deferred_calls_2_level(void);
extern void memcard_flow_update(void);
extern void tie_classes_override_draw_distances_ntsc(void);
extern void play_time_tick_with_pad_idle_ntsc(void);
extern void level_frame_update(void);
extern void level_reduced_frame_update(void);
extern void scripted_scene_update_level(void);
extern void screen_effect_frame_draw(void);
extern void level_objects_update_frame(s32);
extern void screen_effects_init_forward(void);
extern void func_L00_00696418(void);
extern void match_level_state_reset(void);
extern void multiplayer_level_init_ntsc(void);
extern void net_level_connect_ntsc(void);
extern void multiplayer_level_shutdown(void);
extern void net_install_skip_handlers(void);
extern void mp_menu_data_load(void);
extern void mp_menu_update_frame(void);
extern void mp_menu_draw_frame(void);

/* Whether a level is the menu or one of the online levels. */
static inline u8 is_online_level(s32 level) {
    s32 online = 0;

    if (level == 0 || level >= 40) {
        online = 1;
    }
    return online;
}

/* Whether a level is one of the online levels. */
static inline s32 is_arena(s32 level) {
    return level >= 40;
}

/* Adds the hardware timer to the running time and starts it again. */
static inline void add_time(void) {
    elapsed_timer_ticks += *(volatile u32 *)0x10000800;
    *(volatile u32 *)0x10000800 = 0;
}

/* Services the network and the voices in a menu or an online level. */
static inline void serve_online(void) {
    if (D_L00_0021E734 == 1) {
        voice_headset_update();
        net_update();
    }
}

/* The level's main loop: sets up the level and its first game mode, then reads input, updates and draws each frame as
 * the mode asks until the level is left, and tears it down. Mode 15 counts the players that are ready and tells the
 * others when an online match can start. */
void level_main_loop(void) {
    Ready ready;
    s32 previous;
    s32 redraw;
    s32 fade;

    if (current_level == 0 || (current_level >= 41 && current_level <= 79)) {
        D_L00_0021E734 = 1;
    }
    net_install_skip_handlers();
    level_bss_clear();
    level_extra_buffer_alloc();
    font_register_default_fonts();
    if (is_online_level(current_level)) {
        voice_headset_update();
        net_update();
        D_L00_0021E734 = 1;
        split_screen_layout = *hero_count_ptr - 1;
        screen_effects_init_forward();
        D_0021ECE0 = 0;
    } else {
        D_L00_0021E734 = 0;
        if (level_is_current_21_to_35()) {
            *hero_count_ptr = 2;
            split_screen_layout = 1;
            D_L00_0021E738 = 1;
            screen_effects_init_forward();
        } else {
            *hero_count_ptr = 1;
            split_screen_layout = 0;
            D_L00_0021E738 = 0;
        }
        online_session_state_pal.local_hero_count = *hero_count_ptr;
        match_setup_pal = &match_setup_storage;
    }
    if (*hero_count_ptr >= 2) {
        split_screen_load_images();
    }
    if (current_level != 0) {
        if (is_arena(current_level) && online_session_state_pal.f25C == 0) {
            multiplayer_level_init_ntsc();
        } else {
            net_level_connect_ntsc();
        }
    }
    staging_buffer_pool_reset();
    if (current_level == 0) {
        if (frontend_return_screen == 4 || (frontend_return_screen == 5 || frontend_return_screen == 1) || frontend_return_screen == 2) {
            D_L00_0021E720 = -2;
            queued_game_state = 10;
            game_state = 0;
        } else {
            game_state = 0;
            queued_game_state = 10;
            D_L00_0021E720 = 0;
            frontend_return_screen = 0;
        }
    } else {
        game_state = 15;
        D_L00_0021E720 = 15;
        queued_game_state = 15;
    }
    if (D_L00_0021E734 == 0) {
        game_state = 0;
        queued_game_state = -2;
        D_L00_0021E720 = 0;
    }
    frame_counter = 0;
    level_systems_reset_ntsc();
    serve_online();
    if (D_L00_0021E734 == 0) {
        streamed_bank_state_full.bank0_buffer = level_asset_pointers_l00.streamed_bank0_buffer;
        if (streamed_bank_state_full.bank0_id != player_progress.wanted_bank0_id) {
            menu_texture_bank_load_ntsc(player_progress.wanted_bank0_id, 0);
        }
        if (D_L00_0021E734 == 0 && D_L00_0021E738 == 1) {
            streamed_bank_state_full.bank1_buffer = level_asset_pointers_l00.streamed_bank1_buffer;
            if (streamed_bank_state_full.bank1_id != 5) {
                menu_texture_bank_load_ntsc(player_progress.wanted_bank1_id, 1);
            }
        } else {
            streamed_bank_state_full.bank1_id = -1;
            level_asset_pointers_l00.top_ptr = level_asset_pointers_l00.streamed_bank0_buffer;
            streamed_bank_state_full.bank1_buffer = 0;
        }
        if (streamed_bank_state_full.bank2_id != wanted_streamed_texture_bank[0]) {
            func_004628C0(wanted_streamed_texture_bank[0]);
        }
        if (streamed_bank_state_full.bank3_id != requested_second_texture_bank) {
            func_004629A0(requested_second_texture_bank);
        }
        if (streamed_bank_state_full.bank4_id != requested_third_texture_bank) {
            func_00462A80(requested_third_texture_bank);
        }
    } else {
        streamed_bank_state_full.bank0_id = -1;
        streamed_bank_state_full.bank1_id = -1;
        streamed_bank_state_full.bank0_buffer = 0;
        streamed_bank_state_full.bank1_buffer = 0;
    }
    hud_image_buffer_poison();
    gui_init();
    level_load_and_start(1, 0);
    if (D_L00_0021E734 == 1) {
        voice_headset_update();
        net_update();
        if (current_level == 0) {
            mp_menu_data_load();
        }
    }
    memcard_summary_set_difficulty();
    rumble_clear_all();
    if ((D_L00_0021E734 == 0 && D_L00_0021E738 == 1) || *hero_count_ptr >= 2 ||
        (D_L00_0021E734 == 1 && (current_level == 45 || current_level == 42))) {
        tie_classes_override_draw_distances_ntsc();
    }
    moby_update_step_mp();
    serve_online();
    level_change_state.fA = 1;
    if (level_change_state.f8 != 0) {
        level_change_state.f8 = 0;
    }
    D_0021DE1C = 0;
    {
        Progress *progress = &level_progress[(current_level - 1) % 20];

        progress->f300 |= 4;
    }
    if (is_online_level(current_level) && current_level != 0) {
        match_level_state_reset();
        game_state = 15;
    }
    D_L00_0022228C = 0;
    if (current_level == 0) {
        music_play_random_in_range_ntsc(0, 0, 0x400);
    } else if (D_L00_0021E734 == 1) {
        music_play_random_in_range_ntsc(4, 13, 0x400);
    }
    func_00489F10(0);
    func_00159120();
    game_state_apply_pending();
    if (game_state == 0 || game_state == 15 || game_state == 10) {
        func_00489F30__pal();
    }

    while (level_loop_exit_requested == 0) {
        redraw = 0;
        fade = 0;
        add_time();
        chunk_switched = 0;
        previous = game_state;
        depth_probes_run();
        vif0_send_chain_once(D_001170D0);
        packet_buffer_send();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        switch (game_state) {
        case 0:
        case 2:
            gfx_queue_frame_composite(1);
            break;
        default:
            gfx_queue_frame_composite(1);
            break;
        }
        gfx_put_draw_env_pal();
        snd_dispatch_callbacks_ntsc();
        if (D_00222188 == 0) {
            D_00222188 = 1;
            D_00222184 = progressive_scan;
        }
        switch (game_state) {
        case -1:
        case 0:
            switch (split_screen_layout) {
            case -1:
                break;
            case 0:
                D_0021DE28 = 0;
                current_view = 0;
                pad_update_all();
                voice_headset_update();
                level_frame_update();
                voice_headset_update();
                if (frame_pacing_state == 1) {
                    add_time();
                    pad_update_all();
                    level_frame_update();
                    voice_headset_update();
                }
                func_L00_005AF528();
                split_screen_draw_borders_ntsc();
                voice_headset_update();
                break;
            case 1 ... 3:
                split_screen_main_loop();
                if (pending_split_screen_layout != -1) {
                    previous_split_screen_layout = split_screen_layout;
                    split_screen_layout = pending_split_screen_layout;
                    pending_split_screen_layout = -1;
                }
                break;
            }
            break;
        case 8:
            pad_update_all();
            level_objects_update_frame(0);
            screen_effect_frame_draw();
            break;
        case 12:
            pad_update_all();
            level_frame_update();
            func_L00_005AF550();
            break;
        case 16:
            if (game_state_get_stacked() == 10) {
                net_update();
            }
            sound_update();
            card_screen_update();
            break;
        case 10:
            pad_update_all();
            mp_menu_update_frame();
            if (level_loop_exit_requested == 0) {
                mp_menu_draw_frame();
            } else {
                gui_manager_run_deferred_calls_level();
                gui_show_page_pal(0);
                gui_manager_run_deferred_calls_2_level();
            }
            func_L00_005AB748();
            break;
        case 7:
            pad_update_all();
            level_reduced_frame_update();
            frame_draw_blacked_out();
            break;
        case 15: {
            s32 all;

            view_black_fade_l00[0] = view_black_fade_l00[1] = split_screen_fade_view2[0] = split_screen_fade_view2[1] = 1.0f;
            online_session_state_pal.last_clock_change_time = online_session_state_pal.server_time;
            all = 0;
            voice_headset_update();
            net_update();
            if (online_session_state_pal.local_match != 0) {
                if (leave_level_fade_done != 0) {
                    D_0021E268 = 1500;
                    game_state_request(0, 2, 0, 0, 0);
                    break;
                } else {
                    screen_fade_to_black(1, 0);
                    views_set_black_ntsc();
                    leave_level_fade_done = 1;
                }
            } else if (online_session_state_pal.is_host != 0) {
                if (match_setup_pal->slot_states[0] != 8) {
                    s32 count = 0;
                    s32 i;

                    for (i = *hero_count_ptr + *bot_count_ptr; i < 10; i++) {
                        if (match_setup_pal->slot_client_ids[i] != 0xFF && match_setup_pal->slot_states[i] == 8) {
                            count++;
                        }
                    }
                    all = count == match_setup_pal->player_count - *hero_count_ptr - *bot_count_ptr;
                }
            }
            if (online_session_state_pal.local_match == 0) {
                s32 i;

                for (i = 0; i < 10; i++) {
                    Slot *slot = &net_player_records[i];

                    if (slot->fA != 0 && slot->fE == 0 && slot->f8 == 0) {
                        net_set_player_join_callback_pal(slot);
                    }
                }
                if ((online_session_state_pal.is_host == 0 && match_ready_report_sent == 0) || all) {
                    s32 count = 0;
                    s32 k;
                    Hero *hero;

                    for (k = 0, hero = D_L00_00343E78[0]; k < 10; k++, hero = D_L00_00343E78[k]) {
                        if (hero != 0 && hero->net_player != 0 && hero->net_player->f4 != 0) {
                            count++;
                            online_session_state_pal.slot_ready_times[online_session_state_pal.client_slots[hero->net_player->client_id]] = online_session_state_pal.server_time;
                        }
                    }
                    if (count == match_setup_pal->player_count + *bot_count_ptr) {
                        s32 j;
                        Hero *hero;
                        match_ready_report_sent = 1;
                        for (j = 0, hero = &D_L00_00346BE0[0]; j < *hero_count_ptr; j++, hero = &D_L00_00346BE0[j]) {
                            if (online_session_state_pal.is_host != 0) {
                                match_setup_pal->slot_states[hero->player_index] = 8;
                                match_setup_pal->f19C = online_session_state_pal.server_time - 550;
                            } else {
                                s32 failed = 0;

                                ready.slot_state = 8;
                                ready.player_index = hero->player_index;
                                if (online_session_state_pal.local_match == 0) {
                                    failed = dme_send_app(online_session_state_pal.send_flags | 0x40, online_session_state_pal.connection, online_session_state_pal.host_client_id,
                                                           mp_room_slot_message_type, 0x20, &ready);
                                }
                                if (failed != 0) {
                                    match_ready_report_sent = 0;
                                }
                            }
                        }
                    }
                }
                if (timer_tick_pal(&D_0021E268)) {
                    match_setup_pal->slot_states[0] = 8;
                    match_setup_pal->f19C = online_session_state_pal.server_time;
                    D_0021E268 = 1500;
                }
                if (match_setup_pal->slot_states[0] == 8) {
                    if (leave_level_fade_done != 0) {
                        s32 j;

                        match_ready_report_sent = 0;
                        D_0021E268 = 1500;
                        game_state_request(0, 2, 0, 0, 0);
                        for (j = 0; j < *hero_count_ptr; j++) {
                            D_L00_0022CB80[j].f468 = 2;
                        }
                    } else {
                        leave_level_fade_done = 1;
                    }
                } else {
                    views_set_black_ntsc();
                }
            }
            play_time_tick_with_pad_idle_ntsc();
            camera_update_all();
            func_L00_005AF528();
            if (frame_counter > 417) {
                s32 saved = font_current;
                const char *text;

                font_select(0);
                text = text_get(0x1DB2);
                font_draw_string(256.0f, 150.0f, 1.5f, 1.5f, 0x80808080, text, -1, 4, 0, 0x80000000, 0.0f,
                              0.0f);
                font_select(saved);
            }
            break;
        }
        case 1:
            movie_play_sequence(0, 0, 0, 0, 0, 0);
            break;
        case 2:
            pad_update_all();
            scripted_scene_update_level();
            func_L00_005AF578();
            letterbox_draw_ntsc();
            break;
        case 3:
            pad_update_all();
            memcard_flow_update();
            frame_draw_fade_to_black_ntsc();
            break;
        case 4:
            if (game_state_get_stacked() == 10 || game_state_get_stacked() == 16) {
                net_update();
            }
            pad_update_all();
            overlay_update();
            frame_draw_main_views();
            split_screen_draw_borders_ntsc();
            screen_spinner_draw();
            break;
        case 5:
        case 6:
            pad_update_all();
            break;
        case 9:
            pad_update_all();
            credits_update_forward();
            text_screen_draw_forward();
            break;
        case -2:
        case 18:
        default:
            break;
        }
        frame_counter++;
        vif0_send_chain_once(D_001170D0);
        func_L00_0061E1B0();
        func_L00_005F5028();
        if (game_state == 0) {
            pads_rumble_update();
        }
        memcard_update();
        memcard_screen_update();
        if (D_L00_0021E734 == 0 && D_L00_0021E738 == 1) {
            func_L00_005956D0();
        }
        save_indicator_update();
        joint_pool_compact();
        func_L00_005E0ED0();
        block_list_merge_free_ntsc();
        packet_wait_flags(1);
        D_L00_002223C8 = (f32)*(volatile u32 *)0x10000800 / (game_settings[0] == 1 ? 11520.0f : game_settings[0] == 0 ? 9600.0f : game_settings[0] == 2 ? 19200.0f : 0.0f);
        if (D_L00_00346950.f18 == 0 && chunk_switched == 0) {
            if (game_state == 0) {
                frame_end_pace_and_flip();
                play_time_tick();
            } else if (game_state == 2) {
                frame_end_scripted_scene();
                play_time_tick();
            } else {
                sce_gs_sync_v(0);
                frame_pacing_state = 0;
                frame_pacing_state_frames = 0;
                D_L00_0022228C++;
                play_time_tick();
            }
            if (game_state != 3) {
                input_idle_timeout_reached_full = 0;
            }
        }
        gs_reset_display_registers();
        if (game_state == 0 && D_L00_00346950.f18 != 0) {
            redraw = 1;
            fade = 1;
        }
        if (pending_split_screen_layout != -1) {
            s32 split = split_screen_layout == 0 && pending_split_screen_layout != 0;

            previous_split_screen_layout = split_screen_layout;
            split_screen_layout = pending_split_screen_layout;
            pending_split_screen_layout = -1;
            if (split) {
                func_L00_006704C8();
            }
        }
        func_L00_00696418();
        if (level_asset_load.f11 != 0) {
            level_asset_load.f11 = 0;
            redraw = 1;
        }
        if (redraw) {
            level_reload_and_resume(fade);
        } else {
            game_state_apply_pending();
            if (game_state != previous) {
                frame_counter = 0;
            }
            if (chunk_switched != 0) {
                dma_buffer_reset();
            }
        }
        if (D_00222184 != progressive_scan) {
            D_00222184 = progressive_scan;
            video_reset_mode();
            if (progressive_scan != 0) {
                gfx_init_display(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            } else {
                gfx_init_display(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            }
            screen_effects_init_forward();
        }
    }
    if (D_L00_002223C0 != current_level) {
        D_0021DEA0 = current_level;
    }
    multiplayer_level_shutdown();
    serve_online();
    level_scene_shutdown();
    level_extra_buffer_free();
}
