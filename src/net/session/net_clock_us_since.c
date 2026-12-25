/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_clock_since(void *, void *);
extern s32 net_time_to_us(void *, void *);
/* Stores in *out_us the microseconds elapsed since the timestamp start. Returns 0, 2 for a NULL
   argument, or a clock error. */
s32 net_clock_us_since(void *start, void *out_us) {
    s32 elapsed[4];
    s32 error;
    if (start == NULL) {
        return 2;
    }
    if (out_us == NULL) {
        return 2;
    }
    error = net_clock_since(start, elapsed);
    if (error != 0) {
        return error;
    }
    return net_time_to_us(elapsed, out_us);
}
