#include "common.h"
#include "names/game.h"

extern void ui_message_box_close(s32 index);
extern s32 pad_second_player_is_ready();
s32 D_0021F668 = 0;

/* Calls `ui_message_box_close`(0) when a flag is set and `pad_second_player_is_ready` returns nonzero. */
void title_second_pad_warning_close(void) {
    if (D_0021F668 != 0) {
        if (pad_second_player_is_ready() != 0) {
            ui_message_box_close(0);
        }
    }
}
