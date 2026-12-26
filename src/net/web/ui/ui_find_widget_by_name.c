/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 string_compare_ignore_case(s8 *arg0, s8 *arg1);

/* Returns the first widget of the page whose name equals the given one, ignoring case, or 0. At
   most 256 widgets are checked. */
void *ui_find_widget_by_name(s8 *name, u8 *page) {
    s32 i = 0;
    u8 **widgets = (u8 **)(*(u8 **)(page + 0x6358) + 8);
    u8 **cursor;
    u8 *widget;
    if (*widgets != 0) {
        cursor = widgets;
        do {
            widget = *cursor;
            cursor++;
            if (string_compare_ignore_case(((s8 *(*)(u8 *))*(s32 *)(*(u8 **)(widget + 0xB0) + 0x3C))(widget), name) == 0) {
                return widget;
            }
            i++;
            if (*cursor == 0) break;
        } while (i < 0x100);
    }
    return 0;
}
