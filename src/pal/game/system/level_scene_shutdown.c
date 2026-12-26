#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef union {
    s32 i;
    u8 b;
} Chan;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[0x238 - 0x230];
    f32 f238;
    f32 f23C;
    u8 pad240[0x250 - 0x240];
    Chan r;
    Chan g;
    Chan b;
} Fog;

typedef struct {
    u8 pad0[7];
    u8 f07;
} Type2;

typedef struct {
    s32 f00[0x24];
    s32 f90[132];
} Type3;

extern Fog view_render_params;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern Type2 music_state[];
extern Type3 sound_system[];
extern s32 is_online_game;
extern s32 next_level;
extern s32 current_level;
extern s32 D_0022140C;
extern s32 level_file_load_state;
extern u8 shared_scratch_buffer[];

extern s32 level_change_run(void);
extern s32 screen_fade_to_black(s32, s32);
extern void voice_headset_update_pal(void);
extern void net_update(void);
extern void flush_cache(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_00159138(void);
extern s32 snd_dispatch_callbacks(void);
extern void sound_voices_reset(void);
extern void music_stop_and_wait(void);
extern void snd_queue_command_06_no_callback(s32);
extern void snd_queue_command_08(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void disc_level_tables_load(s32, void *);
extern s32 sce_gs_sync_v(s32);
extern void memcard_update(void);
extern void memcard_screen_update(void);
extern s32 level_file_load_update(void);
extern s32 snd_cd_sync(s32);
extern void gfx_remove_dma_handlers(void);

/* Shuts the current scene down: stops sound, releases the loaded sound banks, resets the fog to
   defaults, fills the screen black and keeps updating until the memory card and streaming states
   are idle, then removes the DMA handlers. Skips all of this when `level_change_run` returns nonzero. */
void level_scene_shutdown(void) {
    s32 i;

    if (level_change_run() == 0) {
        if (next_level != 0) {
            screen_fade_to_black(5, 0);
        }
        current_level = next_level;
        level_file_load_state = 0;
        if (is_online_game == 1) {
            voice_headset_update_pal();
            net_update();
        }
        flush_cache(0);
        snd_queue_command_50(2, 0, 0, 0, 0);
        func_00159138();
        snd_dispatch_callbacks();
        sound_voices_reset();
        music_stop_and_wait();
        music_state[0].f07 = 1;
        for (i = 0; i < 132; i++) {
            if (sound_system[0].f90[i]) {
                snd_queue_command_06_no_callback(sound_system[0].f90[i]);
                snd_queue_command_08();
                D_0022140C = 0;
                sound_system[0].f90[i] = 0;
            }
        }
        view_render_params.b.i = 16;
        view_render_params.r.i = 0;
        view_render_params.g.i = 0;
        view_render_params.f228 = 0.0f;
        view_render_params.f22C = 524288.0f;
        view_render_params.f238 = 255.0f;
        view_render_params.f23C = 128.0f;
        fog_color_red = view_render_params.r.b;
        fog_color_green = view_render_params.g.b;
        fog_color_blue = view_render_params.b.b;
        fog_near_distance = view_render_params.f228;
        fog_far_distance = 524288.0f;
        fog_near_intensity = 255.0f;
        fog_far_intensity = 128.0f;
        gfx_set_fill_color(0, 0, 0);
        disc_level_tables_load(current_level, shared_scratch_buffer);
        music_state[0].f07 = 1;
        do {
            flush_cache(0);
            sce_gs_sync_v(0);
            memcard_update();
            memcard_screen_update();
            if (is_online_game == 1) {
                voice_headset_update_pal();
                net_update();
            }
        } while (level_file_load_update() == 0);
        flush_cache(0);
        sce_gs_sync_v(0);
        memcard_update();
        memcard_screen_update();
        if (is_online_game == 1) {
            voice_headset_update_pal();
            net_update();
        }
        while (snd_dispatch_callbacks() != 0) {
        }
        snd_queue_command_08();
        snd_cd_sync(0);
        snd_cd_sync(0);
        music_state[0].f07 = 0;
        gfx_remove_dma_handlers();
    }
    if (is_online_game == 1) {
        voice_headset_update_pal();
        net_update();
    }
}
