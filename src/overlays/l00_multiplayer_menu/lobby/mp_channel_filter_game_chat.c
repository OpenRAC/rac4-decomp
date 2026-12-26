#include "common.h"
#include "names/levels.h"

// Call `mp_channel_set_filter`(arg0, 1, 6, 0, 0, 0).

extern s32 mp_channel_set_filter(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Filters the channel list to type 6 channels. */
s32 mp_channel_filter_game_chat(s32 channels) {
    return mp_channel_set_filter(channels, 1, 6, 0, 0, 0);
}
