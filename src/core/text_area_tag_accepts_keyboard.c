#include "common.h"
#include "names/core.h"

// Return the word at +0x13C.
s32 text_area_tag_accepts_keyboard(void *object) {
    return *(s32 *)((u8 *)object + 0x13C);
}
