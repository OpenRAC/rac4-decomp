#include "common.h"
#include "names/game.h"

/* Sets the partial-text fields of a text widget: the string, its length, a second 16-bit value
   and a second color. */
void ui_text_widget_set_partial_text(u8 *widget, s32 text, s16 length, s16 a3, s32 second_color) {
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x14) = length;
    *(s32 *)(*(u8 **)(widget + 0x40) + 0x10) = text;
    *(s16 *)(*(u8 **)(widget + 0x40) + 0x16) = a3;
    *(s32 *)(*(u8 **)(widget + 0x40) + 0x30) = second_color;
}
