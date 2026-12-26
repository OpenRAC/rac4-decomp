#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Calls and clears the callback in D_0021F164 if set, then calls `memcard_screen_set_state`(6) when `memcard_screen_reply_short` is 3. */
void (*D_0021F164)(void) = 0;
extern s32 memcard_screen_reply_short;
extern void memcard_screen_set_state(int);

/* Memory card screen handler: runs and clears the callback at D_0021F164, then goes to state 6
   on reply 3. */
void memcard_screen_update_load_failed(void) {
    if (D_0021F164 != 0) {
        D_0021F164();
        D_0021F164 = 0;
    }
    if (memcard_screen_reply_short == 3) {
        memcard_screen_set_state(6);
    }
}
