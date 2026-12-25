/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

/* Returns whether the character is white space. */
s32 is_whitespace(s32 ch)
{
    if (ch == ' ') {
        return 1;
    }
    if (ch == '\f') {
        return 1;
    }
    if (ch == '\n') {
        return 1;
    }
    if (ch == '\r') {
        return 1;
    }
    if (ch == '\t') {
        return 1;
    }
    return ch == '\v';
}
