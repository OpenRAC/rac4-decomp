/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef void (*Type1)(void *, f32);
extern s32 voice_streams_stop_all(void *, s32, s32, Type1, void *);
extern void sound_stream_stop_and_wait(s32);
extern void sound_voices_reset(void);
extern void music_stop_and_wait(void);
extern void sound_update(void);
extern s32 snd_dispatch_callbacks(void);
extern s32 sce_gs_sync_v(s32);
extern char D_002214D0[];

/* Flush active work and optionally wait for the transfer engine to finish. */
void audio_stop_all(s32 wait)
{
    voice_streams_stop_all(D_002214D0, 1, 300, 0, 0);
    sound_stream_stop_and_wait(1);
    sound_voices_reset();
    music_stop_and_wait();
    sound_update();
    if (wait) {
        while (snd_dispatch_callbacks())
            sce_gs_sync_v(0);
    }
}
