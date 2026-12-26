#include "common.h"
#include "names/net.h"

/* Returns the address of the widget's four focus neighbor names, at offset 0x84. */
s32 ui_widget_get_focus_links(s32 widget) {
    return widget + 0x84;
}
