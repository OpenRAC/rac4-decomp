#include "common.h"
#include "names/game.h"

extern void gui_element_set_color(s32, s32);

/* Gives button `button` of a context's message box its unselected color. */
void ui_message_box_unhighlight_button(s32 context, s32 button) {
    s32 t;

    t = (button * 2) + 0x130006;
    gui_element_set_color((context << 6) + t, 0x80808080);
}
