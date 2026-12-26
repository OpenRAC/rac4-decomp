#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Calls `message_stop_voice`, sets words 2 and 3 of `message_state_short` to -1, then calls `message_set_mode` with 2 or 0 by the byte at offset 0x27. */
extern void message_set_mode(s32 arg0);
extern void message_stop_voice();
extern s32 message_state_short[];

/* Stops the current message and forgets it, leaving the state in the waiting mode 2 when one is
   pending, otherwise idle. */
void message_cancel_current(void) {
    message_stop_voice();
    message_state_short[2] = -1;
    message_state_short[3] = -1;
    if (((u8 *)message_state_short)[0x27] != 0) {
        message_set_mode(2);
    } else {
        message_set_mode(0);
    }
}
