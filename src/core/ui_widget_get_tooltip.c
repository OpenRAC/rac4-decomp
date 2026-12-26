#include "common.h"
#include "names/core.h"

// Return the word at +0x78.
s32 ui_widget_get_tooltip(void *object) {
    return *(s32 *)((u8 *)object + 120);
}
