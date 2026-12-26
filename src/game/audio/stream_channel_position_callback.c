#include "common.h"
#include "names/game.h"

/* Sound driver callback that stores the returned value at +0x14 of the channel. */
void stream_channel_position_callback(s32 position, s64 user) {
    s32 channel = (s32)user;
    if (channel != 0) {
        *(s32 *)((u8 *)channel + 0x14) = position;
    }
}
