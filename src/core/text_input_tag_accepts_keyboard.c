#include "common.h"
#include "names/core.h"

// Return the word at +0x2B8.
s32 text_input_tag_accepts_keyboard(void *object) {
    return *(s32 *)((u8 *)object + 0x2B8);
}
