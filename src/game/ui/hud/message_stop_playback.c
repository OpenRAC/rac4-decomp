#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void message_set_mode(s32 arg0);
extern void message_stop_voice();
extern s32 message_state_short[];

/* Sets three words of `message_state_short` (offsets 0x14, 0x8, 0xC) to -1 and calls `message_set_mode`(0) when word 0 is nonzero. */
void message_stop_playback(void) {
    if (message_state_short[0] != 0) {
        message_stop_voice();
        message_state_short[2] = -1;
        message_state_short[3] = -1;
        message_state_short[5] = -1;
        message_set_mode(0);
    }
}
