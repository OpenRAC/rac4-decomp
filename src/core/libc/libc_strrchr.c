#include "common.h"
#include "names/core.h"

/* Returns a pointer to the last occurrence of the byte in a string, or NULL if it does not
   occur; searching for 0 returns the terminator. */
s8 *libc_strrchr(s8 *str, s8 ch) {
    s8 *cursor;
    s8 *last_match;
    s8 var_t;
    u8 var_v1;

    cursor = str;
    last_match = NULL;
    var_v1 = (u8) *cursor;
    if (*cursor != 0) {
        do {
            last_match = (((s8) var_v1) == ch) ? cursor : last_match;
            cursor += 1;
            var_t = *cursor;
            var_v1 = (u8) *cursor;
        } while (var_t != 0);
    }
    return ((*cursor == ch) ? cursor : last_match);
}
