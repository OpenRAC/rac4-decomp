#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern void memcard_screen_clear_reply(void);
extern u8 memcard_state[];
extern s32 memcard_request_flags_short;

/* Clear the flag bit 4 in `memcard_request_flags_short`, then raise the pending events for the state block. */
void memcard_screen_update_wait_load(void) {
    u8 *w;
    s32 tmp;

    tmp = memcard_request_flags_short & ~4;
    memcard_request_flags_short = tmp;
    w = memcard_state;
    if (*(s32 *)(w + 0x1C4) == 2) {
        if (*(s32 *)(w + 0x1CC) < 0) {
            if (*(s32 *)(w + 0x1D4) != 0) {
                memcard_screen_clear_reply();
                memcard_screen_set_state(0x16);
            } else {
                memcard_screen_set_state(2);
            }
        }
    }
}
