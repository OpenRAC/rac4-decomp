/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 utf8_byte_class(s32);
/* Returns the byte offset of the UTF-8 character before an offset. */
s32 utf8_prev_char_offset(s8 *text, s32 offset) {
    if (offset > 0) {
        offset--;
        while (offset > 0 && utf8_byte_class(text[offset]) == 4) {
            offset--;
        }
    }
    return offset;
}
