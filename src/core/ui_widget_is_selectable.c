#include "common.h"
#include "names/core.h"

// Return the word at +0x10.
s32 ui_widget_is_selectable(void *object) {
    return *(s32 *)((u8 *)object + 16);
}
