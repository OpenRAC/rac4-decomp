#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern s32 memcard_card_type_view[];
#define D_00171950 (D_00171950_[0])
extern s32 memcard_screen_reply_short;

/* Calls `memcard_screen_set_state` with 4, or with 7 when the second global matches the first at 2. */
void func_00465980(void) {
    if (memcard_card_type != 2) {
        memcard_screen_set_state(4);
    } else if (memcard_screen_reply_short == memcard_card_type) {
        memcard_screen_set_state(7);
    }
}
