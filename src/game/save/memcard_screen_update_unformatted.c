#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(s32);
extern u8 memcard_state[];
extern u8 D_0021EE19;
extern s32 memcard_request_flags_short;

/* Calls `memcard_screen_set_state` with a code picked from the state at `memcard_state` and two flags. */
void memcard_screen_update_unformatted(void) {
    s32 *p = (s32 *)memcard_state;
    if (p[2] != 2) {
        memcard_screen_set_state(4);
    } else if (p[4] != 0) {
        memcard_screen_set_state(5);
    } else if (D_0021EE19 != 0 || (memcard_request_flags_short & 0x1A)) {
        memcard_screen_set_state(8);
    }
}
