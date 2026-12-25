/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

extern s32 utf8_byte_class(s8 arg0);
extern s32 func_01EFD1AC(s8 *arg0, u32 arg1, u32 arg2);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019D7D0[];

// Counts the valid multi-byte sequences in str (len bytes): each lead byte gives the trailing length checked by func_01EFD1AC.
s32 func_01EFD228__pal(s8 *str, u32 len) {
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
            assert_fail(D_0019D7D0, 0x103);
            extra = 0;
            break;
        }
        str++;
        len--;
        if (func_01EFD1AC(str, len, extra)) {
            str += extra;
            len -= extra;
            count++;
        }
    }
    return count;
}
