#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern s32 memcard_card_type_view[];
#define D_00171950 (D_00171950_[0])
extern s32 memcard_screen_reply_short;

/* Calls `memcard_screen_set_state` with 4 when the first global is not 2, or with 0xE when the second is set. */
void memcard_screen_update_no_save_prompt(void) {
    if (memcard_card_type != 2) {
        memcard_screen_set_state(4);
    } else if (memcard_screen_reply_short != 0) {
        memcard_screen_set_state(0xE);
    }
}
