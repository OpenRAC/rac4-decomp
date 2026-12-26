/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern char str_utf8_util_cpp[];
/* Classifies a UTF-8 byte: 0 for ASCII, 1, 2 or 3 for a lead byte with that many followers, 4
   for a follower byte; asserts and returns 5 otherwise. */
s32 utf8_byte_class(s8 byte) {
    s32 kind = 0;
    s32 high_nibble = byte & 0xF0;
    if (high_nibble >= 0x80) {
        kind = 4;
        if ((byte & 0xC0) != 0x80) {
            switch (high_nibble) {
            case 0xC0:
                kind = 1;
                break;
            case 0xF0:
                kind = 3;
                break;
            /* 0xD0-0xDF leads are counted with two followers here, though UTF-8 gives them one. */
            case 0xD0:
            case 0xE0:
                kind = 2;
                break;
            default:
                assert_fail(str_utf8_util_cpp, 0x38);
                kind = 5;
                break;
            }
        }
    }
    return kind;
}
