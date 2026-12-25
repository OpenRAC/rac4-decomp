#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

void memcard_screen_set_state();                                 /* extern */
void func_00465DF8();                                 /* extern */

/* Memory card screen handler: unless the reply is 3, clears the pending card requests and goes
   to state 4. */
void func_00464D98(void) {
    if (memcard_screen_reply != 3) {
        func_00465DF8(0);
        memcard_screen_set_state(4);
    }
}
