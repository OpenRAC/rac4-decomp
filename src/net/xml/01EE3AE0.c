/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

/* Sums a per-character weight over length bytes of text for the XML special characters (4 for '&',
   5 for quotes, 3 for angle brackets, 1 otherwise), probably to size an escaped copy. */
u32 func_01EE3AE0(char *text, u32 length) {
    u32 i;
    u32 total = 0;

    for (i = 0; i < length; i++) {
        switch (text[i]) {
        case '&':
            total += 4;
            break;
        case '"':
        case '\'':
            total += 5;
            break;
        case '<':
        case '>':
            total += 3;
            break;
        default:
            total += 1;
            break;
        }
    }
    return total;
}
