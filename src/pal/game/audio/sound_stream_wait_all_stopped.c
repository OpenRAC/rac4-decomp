#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct AudioEntry {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[0xE];
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} AudioEntry;

extern AudioEntry voice_streams[];
extern f32 frame_delta_seconds;
extern s32 sound_streams_are_idle(void *manager, s32 arg1);
extern void sound_stream_update_all(void *manager, f32 delta);
extern void voice_stream_free(AudioEntry *entry);
extern s32 snd_dispatch_callbacks(void);
extern s32 sce_gs_sync_v(s32 mode);

/* Updates the sound streams frame by frame until none of the listed ones is active or the frame
   limit runs out, calling the callback before each update; then frees every stream still in use. */
void sound_stream_wait_all_stopped(void *manager, s32 streams, s32 frames_left, void (*callback)(s32), s32 callback_arg) {
    AudioEntry *entry;

    for (; !sound_streams_are_idle(manager, streams) && frames_left != 0; frames_left--) {
        if (callback != 0) {
            callback(callback_arg);
        }
        sound_stream_update_all(manager, frame_delta_seconds);
        snd_dispatch_callbacks();
        sce_gs_sync_v(0);
    }
    if (!sound_streams_are_idle(manager, streams)) {
        s32 i;
        for (i = 0; i < 3; i++) {
            entry = voice_streams + i;
            if (entry->state != 0) {
                voice_stream_free(entry);
            }
        }
    }
}
