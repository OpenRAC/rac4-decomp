#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 is_online_game;
extern u8 D_0021EE98;
extern s32 next_level;
extern s32 frame_counter;
extern s32 level_file_load_state;
extern s32 occlusion_mode_full;
u8 D_002209F0 = 0;
u8 D_002209F1 = 0;
u8 D_00220A14 = 0;
u8 D_00220A15 = 0;
s32 pending_tip_id = 0;

void memcard_request_autosave(s32, s32);
void voice_headset_update_pal(void);
void net_update(void);
void level_shutdown_systems(void);
s32 level_change_begin(void);
void packet_buffer_send(void);
void packet_buffer_swap(void);
void gfx_queue_second_draw_env(void);
void display_list_add_setup_packets(void);
void gfx_queue_frame_composite(s32);
void gfx_put_draw_env_pal(void);
void screen_copy_buffer_draw(s32);
void level_render_state_reset(void);
void pad_update_all(void);
s32 level_change_update(s32);
void occlusion_update(void);
void level_change_draw_frame(s32);
void memcard_update(void);
void memcard_screen_update(void);
void packet_wait_flags(s32);
s32 sce_gs_sync_v(s32);
s32 level_file_load_update(void);
void screen_fade_to_black(s32, s32);
void level_wait_pending_io(void);

// Add PAL C for `level_change_run`
s32 level_change_run(void) {
    s32 done;

    if (is_online_game != 1 && D_0021EE98 == 0) {
        memcard_request_autosave(0, next_level);
    }
    if (is_online_game == 1) {
        voice_headset_update_pal();
        net_update();
    }
    if (next_level < 0) {
        level_shutdown_systems();
        return 1;
    }
    if (is_online_game == 1) {
        voice_headset_update_pal();
        net_update();
    }
    level_change_begin();
    if (is_online_game == 1) {
        voice_headset_update_pal();
        net_update();
    }
    D_002209F0 = 0;
    D_002209F1 = 0;
    do {
        packet_buffer_send();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        if (D_00220A14 != 0) {
            display_list_add_setup_packets();
        } else {
            gfx_queue_frame_composite(1);
        }
        gfx_put_draw_env_pal();
        screen_copy_buffer_draw(0);
        level_render_state_reset();
        pad_update_all();
        if (is_online_game == 1) {
            voice_headset_update_pal();
            net_update();
        }
        done = level_change_update(D_002209F0);
        occlusion_mode_full = 0;
        occlusion_update();
        level_change_draw_frame(D_002209F0);
        memcard_update();
        memcard_screen_update();
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        frame_counter++;
        if (pending_tip_id == 0) {
            D_002209F1 = level_file_load_update() != 0;
        }
        D_002209F0 = level_file_load_state >= 10;
    } while (done == 0);
    if (is_online_game == 1) {
        voice_headset_update_pal();
        net_update();
    }
    if (D_00220A15 == 0) {
        screen_fade_to_black(5, 0);
    }
    if (is_online_game == 1) {
        voice_headset_update_pal();
        net_update();
    }
    level_wait_pending_io();
    return 1;
}
