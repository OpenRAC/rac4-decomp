/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_message_box_is_open(s32);
extern u8 D_0021EE18_[];
#define D_0021EE18 (D_0021EE18_[0])

/* Calls `ui_message_box_is_open` with 0 when D_0021EE18 is set, else 4. */
s32 save_dialog_box_is_open(void) {
    s32 box = 4;

    if (D_0021EE18 != 0) {
        box = 0;
    }
    return ui_message_box_is_open(box);
}
