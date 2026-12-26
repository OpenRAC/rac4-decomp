#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 memcard_state[];
void memcard_screen_set_state(s32);

/* Memory card screen handler: clears the card status, queues the card format job (3) when none
   is queued and goes to state 10. */
void memcard_screen_update_start_format(void) {
    s32 *ptr = memcard_state;
    ptr[0x10 / 4] = 0;
    if (ptr[0x1CC / 4] < 0) {
        ptr[0x1D0 / 4] = 0;
        ptr[0x1CC / 4] = 3;
    }
    memcard_screen_set_state(0xA);
}
