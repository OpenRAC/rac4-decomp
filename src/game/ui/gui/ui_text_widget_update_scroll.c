#include "common.h"
#include "names/game.h"

typedef struct TextSettings {
    char pad[0x34];
    f32 scroll_x, scroll_y;
    char pad3C[4];
    u16 flags;
    char pad42[14];
    u8 font;
} TextSettings;
typedef struct TextWidget {
    char pad[0x1C];
    f32 width, height;
    char pad24[0x1C];
    TextSettings *settings;
    char pad44[4];
    f32 text_width, text_height;
} TextWidget;
extern void font_select(s32), ui_text_widget_redraw(TextWidget *), ui_text_widget_advance_scroll(TextWidget *, f32 *, f32, f32);
/* When autoscroll flag 4 is set, measures the text widget's text and advances its horizontal
   (flag 0x80) or vertical scroll; returns 0. */
s32 ui_text_widget_update_scroll(TextWidget *widget)
{
    s32 font = widget->settings->font;
    switch (font) {
    case 1:
        font_select(1);
        break;
    case 2:
        font_select(0);
        break;
    case 0:
    default:
        font_select(0);
        break;
    }
    if (widget->settings->flags & 4) {
        TextSettings *info;
        ui_text_widget_redraw(widget);
        info = widget->settings;
        if (info->flags & 0x80)
            ui_text_widget_advance_scroll(widget, &info->scroll_x, widget->width, widget->text_width);
        else
            ui_text_widget_advance_scroll(widget, &info->scroll_y, widget->height, widget->text_height);
    }
    return 0;
}
