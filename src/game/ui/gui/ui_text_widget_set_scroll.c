#include "common.h"
#include "names/game.h"

typedef struct TextSettings {
    char pad[0x34];
    f32 scroll_x, scroll_y;
    char pad3C[0x12];
    s16 scroll_timer;
    char pad50;
    u8 scroll_mode;
} TextSettings;
typedef struct TextWidget {
    char pad[0x40];
    TextSettings *settings;
    u8 dirty;
} TextWidget;
/* Sets the scroll offsets, clears the scroll timer and sets the scroll mode to 0 when wait_first
   is set, else 1; marks the widget changed. */
void ui_text_widget_set_scroll(TextWidget *widget, s32 wait_first, f32 scroll_x, f32 scroll_y)
{
    widget->settings->scroll_x = scroll_x;
    widget->settings->scroll_y = scroll_y;
    widget->settings->scroll_timer = 0;

    {
        TextSettings *info = widget->settings;
        if (wait_first)
            info->scroll_mode = 0;
        else
            info->scroll_mode = 1;
    }
    widget->dirty = 1;
}
