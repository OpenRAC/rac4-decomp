#include "common.h"
#include "names/game.h"

/* Stores -1 in a local byte and passes its address as the fourth argument. */
extern s32 juggernaut_player_receive(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* Calls `juggernaut_player_receive` with three zeros and a pointer to a byte holding -1. */
void juggernaut_player_clear(void) {
    s8 buf[16];

    buf[0] = -1;
    juggernaut_player_receive(0, 0, 0, buf);
}
