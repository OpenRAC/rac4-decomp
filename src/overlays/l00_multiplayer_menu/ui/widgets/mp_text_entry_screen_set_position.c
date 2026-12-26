#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x260];
    f32 x;
    f32 y;
} Widget;

/* Sets the two coordinates of a widget. */
void mp_text_entry_screen_set_position(Widget *widget, f32 x, f32 y) {
    widget->x = x;
    widget->y = y;
}
