/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strlen(char *);
extern s32 utf8_byte_class(s32);
extern void assert_fail(void *, s32);
extern char str_utf8_util_cpp[];
/* Returns the byte offset of the UTF-8 character after an offset, or the string's length when at
   or past the end. */
s32 utf8_next_char_offset(char *text, s32 offset) {
    s32 len = libc_strlen(text);
    if (offset >= len) {
        return len;
    }
    switch (utf8_byte_class(text[offset])) {
    case 1:
        offset += 2;
        break;
    case 2:
        offset += 3;
        break;
    case 3:
        offset += 4;
        break;
    case 4:
    case 5:
        assert_fail(str_utf8_util_cpp, 0x75);
    case 0:
        offset += 1;
        break;
    }
    return offset;
}
