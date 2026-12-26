#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_state[];

/* Queues memory card operation 0x20 when none is pending (the state word at +0x1CC is negative);
   returns whether operation 0x20 is now queued. */
s32 memcard_queue_common_load(void) {
    s32 val = memcard_state[0x1CC / 4];

    if (val < 0) {
        memcard_state[0x1D0 / 4] = 0;
        memcard_state[0x1CC / 4] = 0x20;
    }

    return memcard_state[0x1CC / 4] == 0x20;
}
