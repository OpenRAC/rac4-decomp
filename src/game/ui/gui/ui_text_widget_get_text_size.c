#include "common.h"
#include "names/game.h"
extern void func_0050F080(void *);
typedef struct {
    char p0[0x48];
    f32 f48;
    f32 f4C;
} Type1;
/* Updates the text measurement of a text widget and returns the width and height of its text. */
void ui_text_widget_get_text_size(Type1 *widget, f32 *out_width, f32 *out_height)
{
    func_0050F080(widget);
    *out_width = widget->f48;
    *out_height = widget->f4C;
}
