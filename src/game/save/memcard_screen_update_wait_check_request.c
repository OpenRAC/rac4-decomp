#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Calls `memcard_screen_set_state` with 4 unless `memcard_card_type` is 2, then with 0xC if `memcard_request_flags_short` has bits 0x806 set. */
extern void memcard_screen_set_state(s32);
extern s32 memcard_card_type_view[];
#define D_00171950 (D_00171950_[0])
extern s32 memcard_request_flags_short;

/* Memory card screen handler: goes to state 4 without a PS2 card, or to state 12 when request
   bits 0x806 are set. */
void memcard_screen_update_wait_check_request(void) {
    if (memcard_card_type != 2) {
        memcard_screen_set_state(4);
    } else if (memcard_request_flags_short & 0x806) {
        memcard_screen_set_state(0xC);
    }
}
