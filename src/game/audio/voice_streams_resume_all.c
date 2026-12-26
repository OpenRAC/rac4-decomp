#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 snd_dispatch_callbacks(void);
extern void sound_stream_update_all(void *, f32);
extern u8 voice_streams_short[];
extern f32 frame_delta_seconds;

/* Asks every active voice stream to resume (flag 4); when `update_now` is set, also updates the
   streams and calls the sound driver once. */
void voice_streams_resume_all(s32 manager, s32 update_now) {
    u8 *slot = voice_streams_short;
    u8 *end = voice_streams_short + 0xF0;
    do {
        if (slot[8] != 0) {
            slot[7] |= 4;
        }
        slot += 0x50;
    } while ((s32) slot < (s32) end);
    if (update_now != 0) {
        sound_stream_update_all((void *) manager, frame_delta_seconds);
        snd_dispatch_callbacks();
    }
}
