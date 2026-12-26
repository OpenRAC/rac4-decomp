#include "common.h"
#include "names/core.h"

// Return the word at +8.
s32 ui_widget_has_focus(void *object) {
    return *(s32 *)((u8 *)object + 8);
}
