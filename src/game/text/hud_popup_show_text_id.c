/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 text_get(s32);
s32 hud_popup_show_message_forward(s32, s32);

/* Looks up the text with the given id and passes it, with the first argument, to `hud_popup_show_message_forward`. */
void hud_popup_show_text_id(s32 a0, s32 text_id) {
    hud_popup_show_message_forward(a0, text_get(text_id));
}
