#include "common.h"
#include "names/core.h"

// Return the word at +0xB4.
s32 text_area_tag_get_value(void *object) {
    return *(s32 *)((u8 *)object + 0xB4);
}
