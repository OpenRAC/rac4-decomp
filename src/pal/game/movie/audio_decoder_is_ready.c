#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[4];
    s32 mode;
    u8 pad08[0x44];
    s32 first;
    s32 second;
} State;

s32 audio_decoder_is_ready(const State *state)
{
    switch (state->mode) {
    case 2:
    case 4:
        return state->second >= state->first;
    case 3:
        return state->second >= 0x1000;
    default:
        return 1;
    }
}
