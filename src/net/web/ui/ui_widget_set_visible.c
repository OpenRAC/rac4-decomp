#include "common.h"
#include "names/net.h"

/* Sets the widget's word at offset 0xA4. */
void ui_widget_set_visible(void *widget, s32 value) {
    *(s32 *)((u8 *)widget + 164) = value;
}
