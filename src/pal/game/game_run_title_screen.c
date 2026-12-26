/* cflags: @divpad */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct MemoryLayout {
    char _p0[0x20];
    u8 *load_buffer;
} MemoryLayout;
typedef struct DiscFileTable {
    char _p0[0x64C];
    s32 base_sector;
    char _p650[8];
    s32 text_sector;
    s32 text_sector_count;
    char _p660[0x28];
    s32 startup_sector;
    s32 startup_sector_count;
} DiscFileTable;
typedef struct GameSettings {
    s32 f0;
    char _p4[0xAF];
    u8 fB3;
    char _pB4[9];
    u8 language;
} GameSettings;
typedef struct Pad {
    char _p0[0x1A0];
    s32 f1A0;
} Pad;
typedef struct Flags {
    char _p0[7];
    u8 f7;
    char _p8[0x20];
} Flags;
typedef struct Hero {
    char _p0[0x2E20];
    f32 health;
} Hero;
typedef struct Block {
    char _p0[8];
    char f8[0x20];
    s32 f28[12];
    s32 f58[10];
} Block;
typedef struct SoundSystem {
    char _p0[0x90];
    s32 sound_handles[0x84];
} SoundSystem;

extern s32 *hero_count_ptr;
extern u8 D_0021EF90;
extern u8 D_0021EE98;
extern s32 D_0021DD04;
extern s32 progressive_scan;
extern MemoryLayout memory_layout;
extern DiscFileTable disc_file_table;
extern GameSettings game_settings;
extern Hero *hero_list[10];
extern Flags music_state;
extern s32 pending_game_state;
extern s32 game_state;
extern s32 D_0021EE40;
extern s32 D_002213E4;
extern s32 frame_counter;
extern s32 D_0021EE60;
extern u8 *D_0022140C;
extern u8 D_003D4F40[];
extern char *level_file_load_state[2];
extern s32 frontend_return_screen;
extern void *level_patch_table;
extern s32 level_change_pending;
extern Pad *first_player_pad;
extern Pad *second_player_pad;
extern u64 elapsed_timer_ticks;
extern u8 D_001170D0[];
extern s32 D_0021DA30;
extern s32 vram_layout[];
extern s32 title_screen_image_index;
extern s32 cutscene_skip_flags;
extern s32 popup_queue[];
extern f32 frame_delta_seconds;
extern f32 D_002213E8;
extern s32 D_0021DD08;
extern SoundSystem sound_system;
extern s32 next_level;
s32 intro_banner_state = 0;
s32 D_0021E26C = 0;
u8 *message_table_buffer = 0;
u8 *message_table_packed_data = 0;
u8 *title_screen_modules_buffer = 0;
u8 *title_screen_compressed_modules = 0;
s32 title_screen_idle_frames = 0;
s32 title_screen_fade_color = 0x80000000;

extern void game_boot_init(void);
extern void level_extra_buffer_alloc(void);
extern void disc_read_wait(s32);
extern u32 disc_read_blocking_pal(s32, void *, u32, u32, u32, s32, s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern void gfx_put_draw_env_pal(void);
extern void gfx_put_draw_env(void);
extern void screen_copy_buffer_draw(s32);
extern void frame_draw_state_setup(void);
extern s32 sce_gs_sync_v(s32);
extern void display_env_apply(void);
extern s32 disc_read_wait_update_streams(s32);
extern u32 file_decompress_from_disc_buffer(const void *, void *);
extern void sound_bank_load_into_slot(u8 *, s32);
extern u8 *title_get_buffer(s32);
extern void hud_header_load_banks(void);
extern void message_table_load_language(u16);
extern void game_state_apply_pending(void);
extern void hud_image_buffer_poison(void);
extern s32 gui_init(void);
extern void ui_player_set_mode_forward(s32, s32);
extern void sound_bank_streaming_stop(void);
extern void iop_extra_modules_release(void);
extern void sound_streaming_stop_without_banks(void);
extern void sound_streaming_start_without_banks(void);
extern void snd_cd_read_sync_pal(s32, s32, u8 *);
extern void level_change_request(s32, s32, s32);
extern void iop_extra_modules_load(u8 *);
extern void sound_bank_streaming_start(u8 *);
extern void mem_clear_even_range(void *, u32);
extern void video_reset_mode(void);
extern void gfx_init_display(s32, s32, s32, s32, s32, s32);
extern void vif0_send_chain_once(u8 *);
extern void packet_buffer_send(void);
extern void packet_buffer_swap(void);
extern void gfx_queue_second_draw_env(void);
extern void gfx_queue_frame_composite(s32);
extern void pad_update_all(void);
extern void intro_banner_update(void);
extern int texture_add_upload_pal(u8 *, s32, s32, s32);
extern void draw_screen_rect_pal(s32, s32, s32, s32, u64);
extern void func_004472B0(void);
extern void texture_uploads_frame_begin(s32);
extern s32 gui_context_select_pal(s32);
extern void gui_sources_update(void);
extern void func_00497580(s32);
extern void gui_run_deferred_calls(void);
extern void gui_show_page_pal(s32);
extern void gui_run_deferred_calls_after_draw(void);
extern void dma_close_draw_section(void);
extern s32 ui_menu_get_page(s32);
extern int popup_queue_push(void *, s32);
extern int popup_queue_show_next_pal(void *);
extern void movie_play_sequence(s32, s32, s32, s32, s32, s32);
extern void stream_update(void);
extern void sound_update(void);
extern void disc_read_update(f32);
extern void memcard_update(void);
extern void memcard_screen_update(void);
extern void packet_wait_flags(s32);
extern void gs_reset_display_registers(void);
extern void snd_queue_command_06_no_callback(s32);
extern void level_scene_shutdown(void);
extern void level_extra_buffer_free(void);

// Starts the game: loads the start-up data, then runs the title screen's loop until a level is asked for and hands over to it.
void game_run_title_screen(void) {
    u8 *data;
    u8 *texts;
    Hero *hero;
    s32 wide;
    s32 n;
    s32 i;
    s32 k;
    s32 h;
    s32 state;

    D_0021EF90 = 0;
    *hero_count_ptr = 1;
    D_0021EE98 = 1;
    *hero_count_ptr = 1;
    if (D_0021DD04 == 1 && D_0021DD08 != 1) {
        intro_banner_state = 7;
    }
    wide = progressive_scan;
    progressive_scan = 0;
    D_0021E26C = 1;
    game_boot_init();
    level_extra_buffer_alloc();
    message_table_buffer = memory_layout.load_buffer;
    message_table_packed_data = message_table_buffer + 0x400000;
    title_screen_modules_buffer = message_table_packed_data + 0x300000;
    title_screen_compressed_modules = title_screen_modules_buffer + 0x100000;
    disc_read_wait(1);
    disc_read_blocking_pal(0, message_table_packed_data, disc_file_table.startup_sector + disc_file_table.base_sector, disc_file_table.startup_sector_count, 0, 0, 0);
    gfx_set_fill_color(0, 0, 0);
    gfx_put_draw_env_pal();
    screen_copy_buffer_draw(0);
    frame_draw_state_setup();
    for (n = 0, hero = hero_list[0]; n < 10; n++, hero = hero_list[n]) {
        if (hero != 0) {
            hero->health = 1.0f;
        }
    }
    music_state.f7 = 0;
    pending_game_state = -2;
    game_state = 0;
    D_0021EE40 = 0;
    D_002213E4 = 0;
    frame_counter = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    frame_counter = 0;
    sce_gs_sync_v(0);
    display_env_apply();
    disc_read_wait_update_streams(1);
    data = message_table_packed_data;
    file_decompress_from_disc_buffer(data + ((Block *)data)->f58[8], memory_layout.load_buffer);
    sound_bank_load_into_slot(memory_layout.load_buffer, 0);
    D_0021EE60 = 0x52;
    D_0022140C = D_003D4F40;
    for (i = 0; i < 4; i++) {
        file_decompress_from_disc_buffer(data + ((Block *)data)->f58[i * 2], title_get_buffer(i));
    }
    for (k = 0; k < 6; k++) {
        ((Block *)data)->f28[k * 2] -= 8;
    }
    level_file_load_state[1] = ((Block *)data)->f8;
    hud_header_load_banks();
    message_table_load_language(game_settings.language);
    game_state_apply_pending();
    hud_image_buffer_poison();
    gui_init();
    ui_player_set_mode_forward(0, 2);
    sound_bank_streaming_stop();
    iop_extra_modules_release();
    sound_streaming_stop_without_banks();
    sound_streaming_start_without_banks();
    texts = title_screen_compressed_modules;
    snd_cd_read_sync_pal(disc_file_table.text_sector + disc_file_table.base_sector, disc_file_table.text_sector_count, texts);
    file_decompress_from_disc_buffer(texts, title_screen_modules_buffer);
    if (level_patch_table != 0) {
        mem_clear_even_range(level_patch_table, 0x10000);
    }
    progressive_scan = wide;
    if (wide == 1) {
        video_reset_mode();
        gfx_init_display(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    }
    while (level_change_pending == 0) {
        if (first_player_pad->f1A0 != 0 || second_player_pad->f1A0 != 0) {
            title_screen_idle_frames = 0;
        }
        elapsed_timer_ticks += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        vif0_send_chain_once(D_001170D0);
        packet_buffer_send();
        packet_buffer_swap();
        gfx_queue_second_draw_env();
        gfx_queue_frame_composite(1);
        gfx_put_draw_env();
        gfx_put_draw_env_pal();
        screen_copy_buffer_draw(0);
        state = game_state;
        D_0021DA30 = vram_layout[11];
        switch (state) {
        case -1:
        case 0:
            if (D_0021E26C != 0) {
                pad_update_all();
                intro_banner_update();
                break;
            }
            texture_add_upload_pal(title_get_buffer(title_screen_image_index) + 0x10, vram_layout[1], 0x200, 0x1A0);
            draw_screen_rect_pal(0, 0x1A0, 0, 0x200, title_screen_fade_color);
            pad_update_all();
            if (title_screen_fade_color != 0) {
                title_screen_fade_color -= 0x1000000;
            }
            if (frontend_return_screen == 2) {
                *hero_count_ptr = 1;
                level_change_request(0, 1, -1);
                sound_bank_streaming_stop();
                iop_extra_modules_load(title_screen_modules_buffer);
                break;
            }
            func_004472B0();
            texture_uploads_frame_begin(0);
            func_004472B0();
            gui_context_select_pal(0);
            func_004472B0();
            gui_sources_update();
            func_004472B0();
            func_00497580(0);
            func_004472B0();
            gui_run_deferred_calls();
            func_004472B0();
            gui_show_page_pal(0);
            func_004472B0();
            gui_run_deferred_calls_after_draw();
            func_004472B0();
            dma_close_draw_section();
            func_004472B0();
            if (ui_menu_get_page(0) == 0x20) {
                if (++title_screen_idle_frames > 6000) {
                    popup_queue[0] = 1;
                    cutscene_skip_flags = 0;
                    if (game_settings.fB3 != 0) {
                        popup_queue_push(popup_queue, 0x17);
                    } else {
                        popup_queue_push(popup_queue, 0x18);
                    }
                    popup_queue_show_next_pal(popup_queue);
                    title_screen_idle_frames = 0;
                }
            }
            break;
        case 1:
            movie_play_sequence(0, 0, 0, 0, 0, 0);
            break;
        case 3:
        case 4:
        case 16:
            pad_update_all();
            disc_read_wait_update_streams(0);
            stream_update();
            break;
        }
        D_002213E4++;
        sound_update();
        disc_read_update(frame_delta_seconds);
        memcard_update();
        memcard_screen_update();
        packet_wait_flags(1);
        D_002213E8 = (f32)*(volatile u32 *)0x10000800 /
                     (game_settings.f0 != 1 ? game_settings.f0 / 2 * 9600.0f + 9600.0f : 11520.0f);
        gs_reset_display_registers();
        game_state_apply_pending();
        if (game_state != state) {
            D_002213E4 = 0;
        }
        frame_counter++;
        sce_gs_sync_v(0);
    }
    for (h = 0; h < 0x84; h++) {
        if (sound_system.sound_handles[h] != 0) {
            snd_queue_command_06_no_callback(sound_system.sound_handles[h]);
            sound_system.sound_handles[h] = 0;
        }
    }
    sound_streaming_stop_without_banks();
    if ((u32)(next_level - 0x29) < 0xF || (u32)(next_level - 0x3D) < 0xF || next_level == 0) {
        iop_extra_modules_load(title_screen_modules_buffer);
    } else {
        sound_bank_streaming_start(title_screen_modules_buffer);
    }
    level_scene_shutdown();
    level_extra_buffer_free();
}
