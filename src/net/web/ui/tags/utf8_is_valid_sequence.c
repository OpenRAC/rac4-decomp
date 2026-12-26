/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 utf8_byte_class(s32);
/* Returns 0 if the second argument is at least the third and one of that many leading bytes is
   not a UTF-8 follower byte, else 1. */
s32 utf8_is_valid_sequence(s8 *text, u32 arg1, u32 arg2) {
    s32 result = 1;
    u32 i;
    if (arg1 >= arg2) {
        for (i = 0; i < arg2 && result; i++) {
            if (utf8_byte_class(text[i]) != 4) {
                result = 0;
            }
        }
    }
    return result;
}
