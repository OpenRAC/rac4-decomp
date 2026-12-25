/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Returns the length of the string at string, looking at no more than max_len bytes; 0 for NULL. */
s32 net_string_length_bounded(s8 *string, s32 max_len)
{
    s32 len;
    s8 *end;
    s8 *p;

    len = 0;
    end = string + max_len;
    if (string == 0)
        return len;
    p = string;
    if (string < end && *string != 0) {
        do {
            p++;
        } while (p < end && *p != 0);
    }
    return p - string;
}
