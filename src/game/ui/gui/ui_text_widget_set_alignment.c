#include "common.h"
#include "names/game.h"
typedef struct {
    char pad[0x44];
    u8 alignment_flags;
} UiTextWidget;
extern void ui_text_widget_set_flags(UiTextWidget *, s32, s32);
/* Sets the text alignment flags from horizontal and vertical choices of 0 or 1; returns 0 if
   either is another value. */
s32 ui_text_widget_set_alignment(UiTextWidget *widget, s32 horizontal, s32 vertical)
{
    s32 center_x = 0;
    s32 valid = 1;
    s32 top_aligned = 0;
    if (horizontal == 0) {
    } else if (horizontal == 1)
        center_x = 1;
    else
        valid = 0;
    if (vertical == 0)
        top_aligned = 1;
    else if (vertical != 1)
        valid = 0;
    ui_text_widget_set_flags(widget, 1, center_x);
    ui_text_widget_set_flags(widget, 2, top_aligned);
    widget->alignment_flags = 1;
    return valid;
}
