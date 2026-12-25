/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(char *);
extern s32 utf8_prev_char_offset(char *, s32);
extern void func_0011A41C(char *, char *, s32);
/* Deletes the UTF-8 character before an offset and returns the new offset. */
s32 utf8_delete_prev_char(char *text, s32 offset) {
    s32 tail_length;
    s32 previous;
    tail_length = libc_strlen(text) - offset;
    previous = utf8_prev_char_offset(text, offset);
    if (tail_length > 0) {
        func_0011A41C(text + previous, text + offset, tail_length);
    }
    text[previous + tail_length] = 0;
    return previous;
}
