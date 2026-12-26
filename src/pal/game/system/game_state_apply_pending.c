/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 offsets[83];
} Row;

typedef struct {
    u8 pad0[0xDAB8];
    s32 header, base;
    u8 padDAC0[0x30];
    Row rows[80];
} Archive;

typedef struct {
    u8 pad0[0x8E];
    s16 loaded;
} State;

extern s32 is_online_game, pending_game_state_pal, D_0021EE40, split_screen_mode, D_0021EE4C;
extern s32 game_state, current_level, game_state_delay_frames, game_state_request_arg, game_state_request_extra_arg;
extern s32 game_state_seven_saved_arg;
extern u8 *game_state_entered_flag;
extern u8 D_0021EE99;
extern f32 level_fade_in_progress, D_002212D0, D_002212D4;
extern s32 *hero_count_ptr;
extern s32 D_00241C00[];
extern f32 camera_fov_tangent[];
extern State level_load_state;
extern Archive disc_file_table_pal;
extern s16 D_002069D4[];
extern u32 packet_buffer_size;
extern u32 D_0023AC0C[];
extern s32 audio_group_fade_levels[];

extern void func_004EAAE0(void *);
extern s32 memcard_screen_get_state(void);
extern void pause_menu_close(void);
extern void game_state_4_leave(void);
extern void movie_restore_game_state(void);
extern void scripted_scene_end(void);
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void view_setup_projection(void);
extern void game_state_7_leave(void);
extern void menu_preview_close_ntsc(void);
extern void game_state_10_leave(void);
extern void game_state_credits_leave(void);
extern void view_instance_lists_reset(void);
extern void map_load_level_image_forward(s32, s32);
extern void func_0047FE68(s32);
extern s32 overlay_get_mode(void);
extern void pause_menu_open_ntsc(s32);
extern void overlay_enter_state(s32, s32);
extern void tip_movie_request(s32);
extern void func_00489F10(s32);
extern s32 disc_read_wait_update_streams(s32);
extern s32 func_004E2AF8(s32);
extern void packet_buffer_set_level_size_ntsc(void);
extern s32 disc_read_start(s32, u32, s32, s32, void *, s32, s32);
extern f32 math_approach(f32 *, f32, f32);
extern void level_chunk_load(s32);
extern void game_state_7_enter(s32, s32);
extern void menu_preview_start(void *);
extern void game_state_10_enter(void);
extern void card_screen_set_mode(s32);
extern void game_state_credits_enter(void);
extern s32 screen_fade_to_black(s32, s32);

/* Finish the active mode and enter the requested one, waiting for the fade when necessary. */
void game_state_apply_pending(void)
{
    s32 waiting;
    s32 i, id, fallback;
    f32 fade, target;

    if (!is_online_game)
        func_004EAAE0(0);
    D_0021EE40 = game_state;
    if (pending_game_state_pal == -2)
        return;
    if (game_state_delay_frames > 0) {
        game_state_delay_frames--;
        return;
    }
    if (!is_online_game && !game_state)
        memcard_screen_get_state();
    switch (game_state) {
    case 0:
        break;
    case 3:
        if (pending_game_state_pal != 4 || game_state_request_arg == 7)
            pause_menu_close();
        break;
    case 4:
        game_state_4_leave();
        break;
    case 1:
        movie_restore_game_state();
        goto reset;
    case 2:
        if (is_online_game)
            break;
        scripted_scene_end();
    reset:
        camera_fov_tangent[0] = 0.62f;
        camera_set_fov(0, 0, 3, 1.11002934f, 0.005f, 0.2f, 0.0f);
        view_setup_projection();
        break;
    case 7:
        game_state_7_leave();
        break;
    case 8:
        menu_preview_close_ntsc();
        break;
    case 10:
        game_state_10_leave();
        break;
    case 9:
        game_state_credits_leave();
        break;
    case 15:
        split_screen_mode = *hero_count_ptr - 1;
        view_instance_lists_reset();
        map_load_level_image_forward(current_level, D_00241C00[0]);
        break;
    case 16:
        break;
    }
    func_0047FE68(10);
    waiting = 0;
    switch (pending_game_state_pal) {
    case 3:
        if (is_online_game) {
            waiting = 0;
            break;
        }
        if (D_0021EE40 != 4 || overlay_get_mode() == 7 ||
            (D_0021EE40 == 4 && overlay_get_mode() == 10) || D_0021EE99)
            pause_menu_open_ntsc(game_state_request_arg);
    case 0:
        waiting = 0;
        break;
    case 4:
        overlay_enter_state(game_state_request_arg, game_state_request_extra_arg);
        break;
    case 1:
        tip_movie_request(game_state_request_extra_arg);
        waiting = 0;
        break;
    case 2:
        if (game_state == 1 || game_state == 2)
            goto enter;
        if (!level_load_state.loaded) {
            level_load_state.loaded = 1;
            if (D_002212D0 > level_fade_in_progress)
                level_fade_in_progress = D_002212D0;
            func_00489F10(0);
            disc_read_wait_update_streams(0);
            if (level_fade_in_progress < 0.25f) {
                id = func_004E2AF8(game_state_request_arg);
                if (disc_file_table_pal.rows[id].offsets[1] > 0) {
                    if (D_002069D4[0])
                        disc_read_wait_update_streams(1);
                    packet_buffer_set_level_size_ntsc();
                    packet_buffer_size -= 4096;
                    disc_read_start(0, D_0023AC0C[0] + packet_buffer_size, disc_file_table_pal.rows[id].offsets[0] + disc_file_table_pal.base,
                                  1, &disc_file_table_pal.header, 0, 0);
                }
            }
        }
        target = 1.12f;
        math_approach(&level_fade_in_progress, target, 0.060000002f);
        fade = level_fade_in_progress < 1.0f ? level_fade_in_progress : 1.0f;
        D_002212D0 = fade;
        D_002212D4 = fade;
        for (i = 5; i >= 0; i--)
            audio_group_fade_levels[i] = (s32)((1.0f - fade) * 1024.0f);
        if (level_fade_in_progress >= target) {
            level_fade_in_progress = 1.0f;
            if (split_screen_mode) {
                D_0021EE4C = 0;
                waiting = 1;
            } else {
                level_chunk_load(game_state_request_arg);
                waiting = 0;
            }
        } else {
            waiting = 1;
        }
        break;
    enter:
        level_chunk_load(game_state_request_arg);
        break;
    case 7:
        fallback = game_state_seven_saved_arg;
        id = game_state_request_arg;
        if (!id)
            id = fallback;
        game_state_7_enter(id, game_state_request_extra_arg);
        break;
    case 8:
        menu_preview_start(0);
        break;
    case 10:
        game_state_10_enter();
        break;
    case 16:
        card_screen_set_mode(game_state_request_arg);
        break;
    case 9:
        game_state_credits_enter();
        break;
    case 15:
        screen_fade_to_black(2, 0);
        break;
    }
    if (!waiting) {
        if (game_state_entered_flag)
            *game_state_entered_flag = 1;
        game_state = pending_game_state_pal;
        pending_game_state_pal = -2;
        game_state_entered_flag = 0;
    }
}
