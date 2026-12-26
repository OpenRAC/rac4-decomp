#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

void memcard_screen_set_state();                                 /* extern */
void memcard_request_clear();                                 /* extern */

/* Memory card screen handler: unless the reply is 3, clears the pending card requests and goes
   to state 4. */
void memcard_screen_update_finished_alternate(void) {
    if (memcard_screen_reply != 3) {
        memcard_request_clear(0);
        memcard_screen_set_state(4);
    }
}
