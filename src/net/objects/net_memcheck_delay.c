/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Wastes time in two empty loops. more is read before it is set, as on the disc: it is whatever $15 held. */
void net_memcheck_delay(void) {
    s32 i;
    s32 more;

    i = 15;
    while (1) {
        if (--i < 0) {
            break;
        }
    }
    i = 16;
    if (more) {
        for (;;) {
            if (!(more = ++i < 16)) {
                break;
            }
        }
    }
}
