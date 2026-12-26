#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

#define TIMER0_COUNT (*(volatile u32 *)0x10000800)

extern s32 split_screen_layout, pending_split_screen_layout, D_0021E730, is_multiplayer, frame_counter, level_loop_exit_requested;
extern s32 game_state, D_0021DDA0, frame_draw_layer_mask, level_frame_count, tie_color_cache_size, tie_cache_memory;
extern s32 *hero_count_ptr;
extern u64 elapsed_timer_ticks;
extern f32 view_black_fade, split_screen_fade_view1, split_screen_fade_view2, split_screen_fade_view3;
extern s32 view_tie_color_buffers[];
extern void (*split_screen_view_setups[])(void);
extern void (*split_screen_view_overlays[])(void);
extern u8 online_session_state[];
typedef struct {
    u8 f0[0x11];
    u8 f11;
} LevelAssetLoad;
extern LevelAssetLoad level_asset_load;
extern u8 D_001170D0[];
extern s32 game_settings[];
typedef struct {
    s32 f0[6];
    s32 f18;
} Session;
extern Session D_00346950;
s32 split_screen_black_frames = 5;

extern s32 sce_gs_sync_v(s32);
extern s32 snd_dispatch_callbacks(void);
extern void net_voice_frame_update(void);
extern void voice_end_frame(void);
extern void camera_update_all(void);
extern void screen_fill_color(s32, s32, s32, s32);
extern void font_request_texture_refresh(void);
extern void gfx_put_draw_env(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_frame_composite(s32);
extern void memcard_screen_update(void);
extern void memcard_update(void);
extern void joint_pool_compact(void);
extern void game_state_apply_pending(void);
extern void scene_callbacks_reset(void);
extern void vif0_send_chain_once(u8 *);
extern void dma_buffer_reset(void);
extern void packet_buffer_swap(void);
extern void packet_buffer_send(void);
extern void packet_wait_flags(s32);
extern void split_screen_draw_borders(void);
extern void save_indicator_update(void);
extern void split_screen_setup_view0(void);
extern void split_screen_setup_view1(void);
extern void split_screen_setup_view2(void);
extern void split_screen_setup_view3(void);
extern void split_screen_sort_views_by_time(s32, s32 *);
extern void split_screen_draw_view(s32, s32, s32, s32);
extern void split_screen_frame_end(void);
extern void func_L00_0059F8D0(s32);
extern void depth_probes_run(void);
extern void func_L00_005E0ED0(void);
extern void block_list_merge_free(void);
extern void func_L00_005F5028(void);
extern void func_L00_0061E1B0(void);
extern void func_L00_00696418(void);

/* Whether a file load asks to leave the loop. */
static __inline__ s32 load_leaves(LevelAssetLoad *load) {
    return load->f11;
}

/* Whether the session asks to leave the loop. */
static __inline__ s32 session_leaves(Session *session) {
    return session->f18;
}

/* The split-screen main loop: runs while there is more than one view and nothing asks to leave it.
   Each frame draws the views in the order `split_screen_sort_views_by_time` gives, then paces the frame against the
   hardware timer. */
void split_screen_main_loop(void) {
    s32 order[8];
    s32 count;

    scene_callbacks_reset();
    if (split_screen_layout == 1) {
        tie_color_cache_size = 0x8000;
        view_tie_color_buffers[0] = tie_cache_memory;
        view_tie_color_buffers[1] = tie_cache_memory + 0x80000;
    } else {
        tie_color_cache_size = 0x8000;
        view_tie_color_buffers[0] = tie_cache_memory;
        view_tie_color_buffers[1] = tie_cache_memory + 0x80000;
    }
    split_screen_view_setups[0] = split_screen_setup_view0;
    split_screen_view_setups[1] = split_screen_setup_view1;
    split_screen_view_setups[2] = split_screen_setup_view2;
    split_screen_view_setups[3] = split_screen_setup_view3;
    split_screen_view_overlays[0] = 0;
    split_screen_view_overlays[1] = 0;
    split_screen_view_overlays[2] = 0;
    split_screen_view_overlays[3] = 0;
    packet_wait_flags(1);
    dma_buffer_reset();
    while (game_state == 0 && split_screen_layout != 0 && pending_split_screen_layout == -1) {
        elapsed_timer_ticks += TIMER0_COUNT;
        TIMER0_COUNT = 0;
        D_0021DDA0 = 1;
        snd_dispatch_callbacks();
        depth_probes_run();
        frame_draw_layer_mask = 0xFF;
        switch (split_screen_layout) {
        case 1:
            split_screen_sort_views_by_time(2, &order[0]);
            split_screen_draw_view(order[0], order[0] + 1, 1, 0);
            font_request_texture_refresh();
            split_screen_draw_view(order[1], order[1] + 1, 0, 1);
            break;
        case 2:
            split_screen_sort_views_by_time(3, &order[4]);
            split_screen_draw_view(order[4], order[4] + 3, 1, 0);
            font_request_texture_refresh();
            split_screen_draw_view(order[5], order[5] + 3, 0, 0);
            font_request_texture_refresh();
            split_screen_draw_view(order[6], order[6] + 3, 0, 1);
            break;
        case 3:
        default:
            split_screen_sort_views_by_time(4, &order[0]);
            split_screen_draw_view(order[0], order[0] + 6, 1, 0);
            font_request_texture_refresh();
            split_screen_draw_view(order[1], order[1] + 6, 0, 0);
            font_request_texture_refresh();
            split_screen_draw_view(order[2], order[2] + 6, 0, 0);
            font_request_texture_refresh();
            split_screen_draw_view(order[3], order[3] + 6, 0, 1);
            break;
        }
        func_L00_0059F8D0(0);
        split_screen_draw_borders();
        if (split_screen_black_frames != 0) {
            screen_fill_color(0, 0, 0, 0x80);
            split_screen_black_frames--;
            view_black_fade = split_screen_fade_view1 = split_screen_fade_view2 = split_screen_fade_view3 = 1.0f;
        }
        packet_wait_flags(1);
        packet_buffer_send();
        packet_buffer_swap();
        vif0_send_chain_once(D_001170D0);
        func_L00_005F5028();
        D_0021E730 = 1;
        split_screen_frame_end();
        func_L00_0059F8D0(0);
        {
            s32 limit = 0x251C;
            s32 pal = game_settings[0];

            count = TIMER0_COUNT;
            if (pal != 0) {
                limit = 0x2D00;
            }
            if (count < limit) {
                sce_gs_sync_v(0);
            }
        }
        if (*hero_count_ptr >= 3) {
            D_0021E730 = 0;
        }
        online_session_state[0x1680] = 1;
        voice_end_frame();
        net_voice_frame_update();
        split_screen_frame_end();
        online_session_state[0x1680] = 0;
        if (*hero_count_ptr >= 2) {
            camera_update_all();
        }
        {
            s32 limit = 0x4B00;
            s32 pal = game_settings[0];

            count = TIMER0_COUNT;
            if (pal != 0) {
                limit = 0x5A00;
            }
            if (limit < count) {
                D_0021DDA0 = 2;
                func_L00_0059F8D0(0);
                split_screen_frame_end();
                if (*hero_count_ptr >= 2) {
                    camera_update_all();
                }
            }
        }
        if (is_multiplayer == 0) {
            memcard_update();
            memcard_screen_update();
            func_L00_0061E1B0();
        }
        frame_counter++;
        game_state_apply_pending();
        save_indicator_update();
        joint_pool_compact();
        func_L00_005E0ED0();
        block_list_merge_free();
        gfx_queue_second_draw_env();
        gfx_queue_frame_composite(1);
        gfx_put_draw_env();
        packet_wait_flags(1);
        sce_gs_sync_v(0);
        level_frame_count++;
        packet_buffer_send();
        packet_buffer_swap();
        func_L00_00696418();
        if (load_leaves(&level_asset_load) != 0 || level_loop_exit_requested != 0 || game_state != 0 || session_leaves(&D_00346950) != 0) {
            return;
        }
    }
}
