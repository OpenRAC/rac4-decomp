#include "common.h"
#include "names/net.h"

/* Returns the word at +0xB8, the size of the text area's text buffer. */
s32 text_area_tag_get_max_length(void *tag) {
    return *(s32 *)((u8 *)tag + 184);
}
