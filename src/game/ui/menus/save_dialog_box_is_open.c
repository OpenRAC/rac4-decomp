/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_message_box_is_open(s32);
extern u8 D_0021EE18_[];
#define D_0021EE18 (D_0021EE18_[0])

/* Calls `ui_message_box_is_open` with 0 when D_0021EE18 is set, else 4. */
void save_dialog_box_is_open(void) {
    ui_message_box_is_open((D_0021EE18 != 0) ? 0 : 4);
}
