#include "common.h"
#include "names/core.h"

// Return the word at +4.
s32 ui_widget_get_id(void *object) {
    return *(s32 *)((u8 *)object + 4);
}
