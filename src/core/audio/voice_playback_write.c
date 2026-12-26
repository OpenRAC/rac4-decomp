#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_playback_start(void);
extern void headset_write(s32, s32, s32, void *);

s32 voice_headset_handle = 0;
s32 voice_playback_active = 0;
s32 voice_playback_write_size = 0;

/* Initializes the headset once, then, if ready, passes the buffer and length to `headset_write`
   and returns the length it reports; otherwise returns 0. */
s32 voice_playback_write(s32 buffer, s32 length) {
    s32 transferred;

    transferred = 0;
    if (voice_playback_active == 0) {
        voice_playback_start();
    }
    if (voice_playback_active == 1) {
        voice_playback_write_size = length;
        headset_write(voice_headset_handle, 1, buffer, &voice_playback_write_size);
        transferred = voice_playback_write_size;
    }
    return transferred;
}
