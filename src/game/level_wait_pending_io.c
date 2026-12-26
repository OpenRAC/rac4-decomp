#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Type171948 {
    u8 pad0[0x1C4];
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
} Type171948;

extern void flush_cache(s32);
extern s32 sce_gs_sync_v(s32);
extern void net_update(void);
extern void voice_headset_update(void);
extern void disc_read_update(f32);
extern s32 disc_read_is_busy(void);
extern void level_render_state_reset(void);
extern s32 level_file_load_update(void);
extern void memcard_screen_update(void);
extern void memcard_update(void);
extern void gfx_remove_dma_handlers(void);
extern void transition_sounds_stop_all(void);
extern Type171948 memcard_state;
extern s32 is_online_game;
extern f32 frame_delta_seconds;
extern u8 music_state_short[];
u8 D_00220951 = 0;
void (*level_change_finish_callback)(void) = 0;

/* Runs the frame loop until the state at `memcard_state` is ready, then calls the registered callback */
void level_wait_pending_io(void) {
    s32 w;

    if (D_00220951 == 0) {
        do {
            flush_cache(0);
            sce_gs_sync_v(0);
            if (is_online_game == 1) {
                voice_headset_update();
                net_update();
            }
            memcard_update();
            memcard_screen_update();
        } while ((D_00220951 = level_file_load_update() != 0) == 0);
    }
    while (memcard_state.f1C4 != 2 || memcard_state.f1CC >= 0) {
        flush_cache(0);
        sce_gs_sync_v(0);
        memcard_update();
        memcard_screen_update();
        if (is_online_game == 1) {
            voice_headset_update();
            net_update();
        }
    }
    transition_sounds_stop_all();
    w = 1;
    while (disc_read_is_busy() != 0) {
        sce_gs_sync_v(0);
        disc_read_update(frame_delta_seconds);
        if (is_online_game == w) {
            voice_headset_update();
            net_update();
        }
    }
    music_state_short[7] = 0;
    gfx_remove_dma_handlers();
    if (level_change_finish_callback != NULL) {
        level_change_finish_callback();
    }
    level_render_state_reset();
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
}
