#include "common.h"
#include "names/game.h"
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
extern void gui_element_set_color(s32, u32);

static inline u32 address(u32 base, u32 offset)
{
    return base + offset;
}

/* Attaches the highlight box to a message box button and colors its text as selected. */
void ui_message_box_highlight_button(s32 context, s32 button)
{
    ui_box_set_rect_from_element(context, 3, ((u32)context << 6) + address((u32)button << 1, 0x130005), 0);
    gui_element_set_color(((u32)context << 6) + address((u32)button << 1, 0x130006), 0x80D0D0D0U);
}
