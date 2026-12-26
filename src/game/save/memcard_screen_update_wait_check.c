#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    s32 mode;
    s32 free_kb;
    s32 card_status;
    u8 pad14[4];
    s16 f18;
    u8 pad1A[6];
    s32 f20;
    u8 pad24[0x1A0];
    s32 f1C4, f1C8, queued_state, f1D0, error;
} MemcardState;

extern MemcardState memcard_state[];
extern void memcard_screen_set_state(s32);
extern void memcard_request_clear(s32);

/* Choose the next state for an idle transition. */
void memcard_screen_update_wait_check(void)
{
    MemcardState *state = memcard_state;

    if (state->f1C4 == 2 && state->queued_state < 0) {
        if (state->error) {
            memcard_request_clear(0);
            memcard_screen_set_state(14);
        } else if (state->mode != 2) {
            memcard_screen_set_state(4);
        } else if (state->f18 == -2) {
            if (state->free_kb + state->f20 < 400) {
                memcard_screen_set_state(21);
            } else {
                memcard_screen_set_state(14);
            }
        } else if (state->f18 >= -1) {
            memcard_screen_set_state(18);
        }
    }
}
