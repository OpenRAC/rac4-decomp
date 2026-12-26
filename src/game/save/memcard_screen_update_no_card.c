#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_state[];
extern s32 memcard_request_flags;
extern void memcard_screen_set_state(s32);

/* Clear the pending-state fields and resume state 6. */
void memcard_screen_update_no_card(void)
{
    s32 *state = memcard_state;
    memcard_request_flags &= ~0x4000;
    state[0x1CC / 4] = -1;
    state[0x1D0 / 4] = -1;
    memcard_screen_set_state(6);
}
