/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_clock_read(void *);
extern s32 net_time_difference(void *, void *, void *);
/* Stores in out the time elapsed since the timestamp start. Returns 0, 2 for a NULL argument, or
   a clock error. */
s32 net_clock_since(void *start, void *out) {
    s32 now[4];
    s32 error;
    if (start == NULL) {
        return 2;
    }
    if (out == NULL) {
        return 2;
    }
    error = net_clock_read(now);
    if (error != 0) {
        return error;
    }
    return net_time_difference(start, now, out);
}
