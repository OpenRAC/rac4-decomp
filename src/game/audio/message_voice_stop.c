/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 message_voice_stream_handle;
extern u8 D_002214D0[];

extern s32 voice_stream_stop(void *, s32, f32);

/* Stops the directly played message voice at once. Returns 1 when there was one. */
s32 message_voice_stop(void)
{
    return voice_stream_stop(D_002214D0, message_voice_stream_handle, 0.0f) != 0;
}
