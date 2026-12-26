#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Runs the pending callback once, arms the state flag if clear, then calls `memcard_screen_set_state`(1). */
extern void memcard_screen_set_state(int);
extern u8 memcard_state[];
void (*D_0021F164)(void) = 0;

/* Memory card screen handler: runs and clears the callback at D_0021F164, sets the skip flag
   when no error is recorded, then goes to state 1. */
void memcard_screen_update_load_done(void) {
    s32 *s;

    if (D_0021F164 != 0) {
        D_0021F164();
        D_0021F164 = 0;
    }
    s = (s32 *)memcard_state;
    if (s[0x1D4 / 4] == 0) {
        s[0x1E4 / 4] = 1;
    }
    memcard_screen_set_state(1);
}
