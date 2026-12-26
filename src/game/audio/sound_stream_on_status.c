#include "common.h"
#include "names/game.h"

/* Calls `voice_stream_free` on the record found for stream_handle unless arg0 is set or the record's first word is 0xFFFFFFFF. */
extern void voice_stream_free(void *arg0);
extern void *voice_stream_from_handle(u32 arg0);

/* Callback that frees a stream when the result is 0, unless the stream's sound handle is -1. */
void sound_stream_on_status(s32 result, s64 stream_handle) {
    s32 *stream;

    stream = voice_stream_from_handle((u32) stream_handle);
    if (stream != NULL) {
        if (result == 0) {
            if (*stream != 0xFFFFFFFF) {
                voice_stream_free(stream);
            }
        }
    }
}
