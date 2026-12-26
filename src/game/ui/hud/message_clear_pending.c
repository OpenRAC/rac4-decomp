#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 message_state_pending_flag_short_view[];
#define D_23F2A7 (D_23F2A7_[0])

/* Clears the message state's pending flag. */
void message_clear_pending(void) {
    message_state_pending_flag = 0;
}
