#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[8];
} MusicState;

typedef struct {
    u8 pad0[0x90];
    s32 bank_handles[0x84];
} SoundSystem;

typedef struct {
    u8 pad0[0x228];
    f32 fog_near;
    f32 fog_far;
    u8 pad230[8];
    f32 fog_near_amount;
    f32 fog_far_amount;
    u8 pad240[0x10];
    s32 fog_red;
    s32 fog_green;
    s32 fog_blue;
} ViewRenderParams;

typedef struct {
    u8 pad0[0x1C4];
    s32 state;
    u8 pad1C8[4];
    s32 f1CC;
} MemcardState;

extern s32 is_online_game;
extern s32 next_level;
extern s32 current_level;
extern s32 level_file_load_state;
extern MusicState music_state;
extern SoundSystem sound_system;
extern s32 D_0022130C;
extern ViewRenderParams view_render_params;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern u8 shared_scratch_buffer[];
extern MemcardState memcard_state;

extern s32 level_change_run(void);
extern void screen_fade_to_black(s32, s32);
extern void voice_headset_update(void);
extern void net_update(void);
extern void flush_cache(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_00159128(void);
extern s32 snd_dispatch_callbacks(void);
extern void sound_voices_reset(void);
extern void music_stop_and_wait(void);
extern void snd_queue_command_06_no_callback(s32);
extern void snd_queue_command_08(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void disc_level_tables_load(s32, u8 *);
extern void sce_gs_sync_v(s32);
extern void memcard_update(void);
extern void memcard_screen_update(void);
extern s32 level_file_load_update(void);
extern s32 snd_cd_sync(s32);
extern void gfx_remove_dma_handlers(void);

/* Shuts the current scene down: stops sound, releases the loaded sound banks, resets the fog to
   defaults, fills the screen black and keeps updating until the memory card and streaming states
   are idle, then removes the DMA handlers. Skips all of this when `level_change_run` returns nonzero. */
void level_scene_shutdown(void) {
    if (level_change_run() == 0) {
        s32 i;
        if (next_level != 0) {
            screen_fade_to_black(6, 0);
        }
        current_level = next_level;
        level_file_load_state = 0;
        if (is_online_game == 1) {
            voice_headset_update();
            net_update();
        }
        flush_cache(0);
        snd_queue_command_50(2, 0, 0, 0, 0);
        func_00159128();
        snd_dispatch_callbacks();
        sound_voices_reset();
        music_stop_and_wait();
        music_state.f7 = 1;
        for (i = 0; i < 0x84; i++) {
            if (sound_system.bank_handles[i] != 0) {
                snd_queue_command_06_no_callback(sound_system.bank_handles[i]);
                snd_queue_command_08();
                D_0022130C = 0;
                sound_system.bank_handles[i] = 0;
            }
        }
        view_render_params.fog_red = 0;
        view_render_params.fog_green = 0;
        view_render_params.fog_blue = 0x10;
        view_render_params.fog_near = 0.0f;
        view_render_params.fog_far = 524288.0f;
        view_render_params.fog_near_amount = 255.0f;
        view_render_params.fog_far_amount = 128.0f;
        fog_color_red = view_render_params.fog_red;
        fog_color_green = view_render_params.fog_green;
        fog_color_blue = view_render_params.fog_blue;
        fog_near_distance = view_render_params.fog_near;
        fog_far_distance = 524288.0f;
        fog_near_intensity = 255.0f;
        fog_far_intensity = 128.0f;
        gfx_set_fill_color(0, 0, 0);
        disc_level_tables_load(current_level, shared_scratch_buffer);
        music_state.f7 = 1;
        do {
            flush_cache(0);
            sce_gs_sync_v(0);
            memcard_update();
            memcard_screen_update();
            if (is_online_game == 1) {
                voice_headset_update();
                net_update();
            }
        } while (level_file_load_update() == 0);
        while (memcard_state.state != 2 || memcard_state.f1CC >= 0) {
            flush_cache(0);
            sce_gs_sync_v(0);
            memcard_update();
            memcard_screen_update();
            if (is_online_game == 1) {
                voice_headset_update();
                net_update();
            }
        }
        while (snd_dispatch_callbacks() != 0) {
        }
        snd_queue_command_08();
        snd_cd_sync(0);
        snd_cd_sync(0);
        music_state.f7 = 0;
        gfx_remove_dma_handlers();
    }
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
}
