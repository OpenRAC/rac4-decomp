#include "common.h"
#include "names/game.h"

typedef struct Type2 {
    char pad[0x34];
    f32 f34, f38;
    char pad3C[4];
    u16 f40;
    char pad42[14];
    u8 f50;
} Type2;
typedef struct Type1 {
    char pad[0x1C];
    f32 f1C, f20;
    char pad24[0x1C];
    Type2 *f40;
    char pad44[4];
    f32 f48, f4C;
} Type1;
extern void func_00454350(s32), func_0050F080(Type1 *), func_0050F438(Type1 *, f32 *, f32, f32);
/* When autoscroll flag 4 is set, measures the text widget's text and advances its horizontal
   (flag 0x80) or vertical scroll; returns 0. */
s32 ui_text_widget_update_scroll(Type1 *widget)
{
    s32 font = widget->f40->f50;
    switch (font) {
    case 1:
        func_00454350(1);
        break;
    case 2:
        func_00454350(0);
        break;
    case 0:
    default:
        func_00454350(0);
        break;
    }
    if (widget->f40->f40 & 4) {
        Type2 *info;
        func_0050F080(widget);
        info = widget->f40;
        if (info->f40 & 0x80)
            func_0050F438(widget, &info->f34, widget->f1C, widget->f48);
        else
            func_0050F438(widget, &info->f38, widget->f20, widget->f4C);
    }
    return 0;
}
