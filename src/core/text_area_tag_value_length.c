#include "common.h"
#include "names/core.h"

// Return the word at +0xD4.
s32 text_area_tag_value_length(void *object) {
    return *(s32 *)((u8 *)object + 0xD4);
}
