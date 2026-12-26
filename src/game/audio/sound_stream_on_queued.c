#include "common.h"
#include "names/game.h"

extern void *sound_from_handle(s16);
extern void voice_stream_free(void *arg0);
extern void *voice_stream_from_handle(u32 arg0);

/* Callback for a queued stream: stores the new sound handle in the sound slot and in the stream
   and marks it buffering, or frees the stream when the handle is 0. */
void sound_stream_on_queued(s32 sound_handle, s64 stream_handle) {
    u8 *stream;
    s32 *sound;

    stream = voice_stream_from_handle((u32)stream_handle);
    if (stream != NULL) {
        if (sound_handle != 0) {
            sound = sound_from_handle(*(s16 *)(stream + 0xC));
            if (sound != NULL) {
                *sound = sound_handle;
                *(s32 *)stream = sound_handle;
                stream[8] = 3;
            }
        } else {
            voice_stream_free(stream);
        }
    }
}
