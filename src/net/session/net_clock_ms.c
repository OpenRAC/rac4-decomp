/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_clock_since_start(void *);
extern s32 net_time_to_ms(void *, void *);
/* Stores in *out_ms the milliseconds elapsed since the network clock started. Returns 0 or an
   error code. */
s32 net_clock_ms(void *out_ms) {
    s32 elapsed[4];
    s32 error;
    if (out_ms == NULL) {
        return 2;
    }
    error = net_clock_since_start(elapsed);
    if (error != 0) {
        return error;
    }
    return net_time_to_ms(elapsed, out_ms);
}
