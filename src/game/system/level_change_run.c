#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 sce_gs_sync_v(s32);
extern void net_update(void);
extern void voice_headset_update(void);
extern void occlusion_update(void);
extern void level_render_state_reset(void);
extern void screen_fade_to_black(s32, s32);
extern void gfx_put_draw_env(void);
extern void screen_copy_buffer_draw(s32);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_frame_composite(s32 alternate);
extern s32 level_file_load_update(void);
extern void memcard_screen_update(void);
extern void memcard_update(void);
extern void memcard_request_autosave(s32, s32);
extern void pad_update_all(void);
extern void packet_buffer_swap(void);
extern void packet_buffer_send(void);
extern void packet_wait_flags(s32 mask);
extern void level_change_draw_frame(s32 arg0);
extern s32 level_change_update(s32 value);
extern void level_shutdown_systems(void);
extern s32 level_change_begin(void);
extern void level_wait_pending_io(void);
extern void display_list_add_setup_packets(void);
extern s32 is_online_game;
extern u8 D_0021EE18;
extern s32 level_file_load_state_short;
extern s32 frame_counter_short;
extern s32 next_level_short;
u8 level_change_load_finished = 0;
s8 D_00220951 = 0;
u8 D_00220974 = 0;
u8 D_00220975 = 0;
s32 pending_tip_id = 0;
s32 occlusion_mode_full = 0;

// Runs the frame loop of the mode until it finishes, then hands over to the next stage.
s32 level_change_run(void) {
    s32 s0;

    if (is_online_game != 1) {
        if (D_0021EE18 == 0) {
            memcard_request_autosave(0, next_level_short);
        }
    }
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    if (next_level_short < 0) {
        level_shutdown_systems();
        return 1;
    }
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    level_change_begin();
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    level_change_load_finished = 0;
    D_00220951 = 0;
    do {
        packet_buffer_send();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        if (D_00220974 != 0) {
            display_list_add_setup_packets();
        } else {
            gfx_queue_frame_composite(1);
        }
        gfx_put_draw_env();
        screen_copy_buffer_draw(0);
        level_render_state_reset();
        pad_update_all();
        if (is_online_game == 1) {
            voice_headset_update();
            net_update();
        }
        s0 = level_change_update(level_change_load_finished);
        occlusion_mode_full = 0;
        occlusion_update();
        level_change_draw_frame(level_change_load_finished);
        memcard_update();
        memcard_screen_update();
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter_short = frame_counter_short + 1;
        if (pending_tip_id == 0) {
            D_00220951 = level_file_load_update() != 0;
        }
        level_change_load_finished = level_file_load_state_short >= 10;
    } while (s0 == 0);
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    if (D_00220975 == 0) {
        screen_fade_to_black(6, 0);
    }
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    level_wait_pending_io();
    return 1;
}
