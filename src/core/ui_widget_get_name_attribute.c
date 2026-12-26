#include "common.h"
#include "names/core.h"

// Return the word at +0x34.
s32 ui_widget_get_name_attribute(void *object) {
    return *(s32 *)((u8 *)object + 52);
}
