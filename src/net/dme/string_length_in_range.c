/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern u32 net_string_length_bounded(s32, u32);
/* Returns whether the string's length, measured up to range[1], is at least range[0] and below
   range[1]. */
s32 string_length_in_range(s32 text, u32 *range) {
    u32 length = net_string_length_bounded(text, range[1]);
    return length >= range[0] && length < range[1];
}
