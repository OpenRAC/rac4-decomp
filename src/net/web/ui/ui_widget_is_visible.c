#include "common.h"
#include "names/net.h"

/* Returns the widget's word at offset 0xA4. */
s32 ui_widget_is_visible(void *widget) {
    return *(s32 *)((u8 *)widget + 164);
}
