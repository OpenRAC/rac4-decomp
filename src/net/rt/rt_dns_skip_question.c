/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_read_u8(u8 *, u8 *);

/* Skips a list of length-prefixed names and the five bytes behind it; 0xC35A when the cursor passes the end.
 * The do { } while (0) keeps the last sum in front of the status, as on the disc. */
s32 rt_dns_skip_question(void *unused, u8 *data, u32 size, u32 *cursor) {
    u8 length = 0;
    u32 at;
    s32 status;
    do {
        dme_read_u8(data + *cursor, &length);
        if (length == 0) {
            break;
        }
        *cursor += length + 1;
        if (size < *cursor) {
            return 0xC35A;
        }
    } while (1);
    do {
        at = *cursor + 5;
    } while (0);
    status = 0xC35A;
    *cursor = at;
    if (size >= at) {
        status = 0;
    }
    return status;
}
