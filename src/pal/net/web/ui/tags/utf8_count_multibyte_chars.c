/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s32 utf8_byte_class(s8 arg0);
extern s32 utf8_is_valid_sequence(s8 *arg0, u32 arg1, u32 arg2);
extern void assert_fail(char *arg0, s32 arg1);
extern char str_utf8_util_cpp[];

// Counts the valid multi-byte sequences in str (len bytes): each lead byte gives the trailing length checked by `utf8_is_valid_sequence`.
s32 utf8_count_multibyte_chars(s8 *str, u32 len) {
    s32 count = 0;
    u32 extra;

    while (len != 0) {
        switch (utf8_byte_class(*str)) {
        case 3:
            extra = 3;
            break;
        case 2:
            extra = 2;
            break;
        case 1:
            extra = 1;
            break;
        case 0:
        case 4:
            extra = 0;
            break;
        case 5:
        default:
            assert_fail(str_utf8_util_cpp, 0x103);
            extra = 0;
            break;
        }
        str++;
        len--;
        if (utf8_is_valid_sequence(str, len, extra)) {
            str += extra;
            len -= extra;
            count++;
        }
    }
    return count;
}
