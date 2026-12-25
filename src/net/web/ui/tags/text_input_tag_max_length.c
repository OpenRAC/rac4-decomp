#include "common.h"
#include "names/net.h"

/* Returns the text input's maximum length, the word at +0x2D8. */
s32 text_input_tag_max_length(void *tag) {
    return *(s32 *)((u8 *)tag + 728);
}
