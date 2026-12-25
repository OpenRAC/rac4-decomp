#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_screen_reply;

void memcard_screen_set_state();                                 /* extern */

/* Memory card screen handler: goes to state 11 on reply 3. */
void func_00465800(void) {
    if (memcard_screen_reply == 3) {
        memcard_screen_set_state(0xB);
    }
}
