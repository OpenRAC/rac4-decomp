#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct MemcardState {
    char p[0x10];
    int card_status;
    char q[0x1B0];
    int f1C4, f1C8, queued_state, queued_port;
} MemcardState;
extern MemcardState memcard_state[];
extern int memcard_request_flags;
extern void memcard_screen_set_state(int);
/* Begin the pending transition and clear its flags and counters. */
void memcard_screen_update_start_check(void)
{
    if (memcard_state[0].f1C4 == 2 && memcard_state[0].queued_state < 0) {
        memcard_state[0].queued_state = 7;
        memcard_state[0].card_status = 0;
        memcard_request_flags &= ~0x800;
        memcard_state[0].queued_port = 0;
        memcard_screen_set_state(13);
    }
}
