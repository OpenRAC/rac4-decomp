#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void screen_fade_to_black(s32 a, s32 b);
extern void fill_words(void *p, s32 v, s32 n);
extern void music_restart_track(s32 a, s32 b, s32 c);
extern void music_request_stop(void);
extern void dma_buffer_reset(void);
extern s32 audio_group_fade_levels[];
extern s32 pending_game_state;
extern void (*scripted_scene_end_callback)(s32);
extern s32 scripted_scene_end_callback_arg;
extern u8 sound_system[];
extern s32 cutscene_skip_flags;
extern s32 movie_saved_music_track;
extern s32 D_0023A860[];

/* Init sequence, then run and clear a pending callback when allowed */
void movie_restore_game_state(void) {
    void (*cb)(s32);

    if (cutscene_skip_flags == 0) {
        cutscene_skip_flags = 1;
    }
    screen_fade_to_black(4, 0);
    fill_words(audio_group_fade_levels, 0x400, 0x18);
    music_restart_track(movie_saved_music_track, 1, 0x400);
    music_request_stop();
    sound_system[0x43] |= 0x10;
    dma_buffer_reset();
    cb = scripted_scene_end_callback;
    if (cb != 0 && D_0023A860[0] == 0 && pending_game_state != 2 && pending_game_state != 1) {
        cb(scripted_scene_end_callback_arg);
        scripted_scene_end_callback = 0;
        scripted_scene_end_callback_arg = 0;
    }
}
