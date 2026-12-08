/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

/* Sums a per-character weight over len bytes of s: 4 for '&', 5 for quotes, 3 for '<' and '>', 1 otherwise. */
u32 func_01EE3AE0(char *s, u32 len) {
    u32 i;
    u32 n = 0;

    for (i = 0; i < len; i++) {
        switch (s[i]) {
        case '&':
            n += 4;
            break;
        case '"':
        case '\'':
            n += 5;
            break;
        case '<':
        case '>':
            n += 3;
            break;
        default:
            n += 1;
            break;
        }
    }
    return n;
}
