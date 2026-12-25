#include "common.h"
#include "names/game.h"

/* Changes the byte at offset 8 of the object from func_0048A970 from 3 to 4 when arg0 is neither 0 nor 0xFFFFFFFF. */
extern void *func_0048A970(u32 arg0);

/* Callback that moves a buffering stream (state 3) to the ready state (4) when the result is
   neither 0 nor -1. */
void sound_stream_on_buffered(u32 result, s64 stream_handle) {
    u8 *stream;

    stream = func_0048A970((s32) stream_handle);
    if (stream != NULL && result != 0 && result != 0xFFFFFFFF) {
        if (stream[8] == 3) {
            stream[8] = 4;
        }
    }
}
