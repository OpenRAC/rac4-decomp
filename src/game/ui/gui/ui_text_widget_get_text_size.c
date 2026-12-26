#include "common.h"
#include "names/game.h"
extern void ui_text_widget_redraw(void *);
typedef struct {
    char p0[0x48];
    f32 text_width;
    f32 text_height;
} TextWidget;
/* Updates the text measurement of a text widget and returns the width and height of its text. */
void ui_text_widget_get_text_size(TextWidget *widget, f32 *out_width, f32 *out_height)
{
    ui_text_widget_redraw(widget);
    *out_width = widget->text_width;
    *out_height = widget->text_height;
}
