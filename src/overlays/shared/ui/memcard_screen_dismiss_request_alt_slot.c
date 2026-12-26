#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

void memcard_screen_set_state();                                 /* extern */
void memcard_request_clear();                                 /* extern */

/* Unless the memory card screen's reply is 3, calls `memcard_request_clear` with 0 and sets the screen to
   state 4. */
void memcard_screen_dismiss_request_alt_slot(void) {
    if (memcard_screen_reply != 3) {
        memcard_request_clear(0);
        memcard_screen_set_state(4);
    }
}
