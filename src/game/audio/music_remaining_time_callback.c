/* cflags: -G0 */
/* C adapted from rac3-decomp func_003A2EE8 (NTSC-U func_003A2DA8, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x10]; s16 f10; u8 pad2[6]; s32 remaining_time; } MusicChannel;
typedef struct { u8 pad[0x2C]; s16 crossfade_state; s16 pad2; s32 crossfade_time; s32 x34; } MusicState;
extern MusicState music_state[];
/* Callback that stores the remaining stream time; when the channel is ready and a crossfade is
   waiting, starts it with a quarter of that time as its second value. */
void music_remaining_time_callback(s32 time_left, long user) {
    MusicChannel *channel = (MusicChannel *)(s32)user;
    if (channel) {
        channel->remaining_time = time_left;
        if (channel->f10) {
            MusicState *stream = music_state;
            if (stream->crossfade_state == 1 && time_left != 0) {
                stream->crossfade_state = 2;
                stream->crossfade_time = channel->remaining_time;
                stream->x34 = channel->remaining_time / 4;
            }
        }
    }
}
