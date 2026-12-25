#include "common.h"
#include "names/game.h"

typedef struct Type2 {
    char pad[0x34];
    f32 scroll_x, scroll_y;
    char pad3C[0x12];
    s16 scroll_timer;
    char pad50;
    u8 scroll_mode;
} Type2;
typedef struct Type1 {
    char pad[0x40];
    Type2 *f40;
    u8 dirty;
} Type1;
/* Sets the scroll offsets, clears the scroll timer and sets the scroll mode to 0 when wait_first
   is set, else 1; marks the widget changed. */
void ui_text_widget_set_scroll(Type1 *widget, s32 wait_first, f32 scroll_x, f32 scroll_y)
{
    widget->f40->scroll_x = scroll_x;
    widget->f40->scroll_y = scroll_y;
    widget->f40->scroll_timer = 0;

    {
        Type2 *info = widget->f40;
        if (wait_first)
            info->scroll_mode = 0;
        else
            info->scroll_mode = 1;
    }
    widget->dirty = 1;
}
