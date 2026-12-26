/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} NetTime;

/* Stores in out the difference end - start of two (seconds, microseconds) timestamps, or zero
   when end is earlier. Returns 0, or 2 for a NULL argument. */
s32 net_time_difference(NetTime *start, NetTime *end, NetTime *out) {
    if (start == 0) {
        return 2;
    }
    if (end == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    if (start->seconds == end->seconds) {
        if (start->microseconds > end->microseconds) {
            out->seconds = 0;
            out->microseconds = 0;
            return 0;
        }
        out->seconds = 0;
        out->microseconds = end->microseconds - start->microseconds;
    } else if (start->seconds < end->seconds) {
        if (end->microseconds < start->microseconds) {
            out->seconds = end->seconds - start->seconds - 1;
            out->microseconds = 1000000 - (start->microseconds - end->microseconds);
        } else {
            out->seconds = end->seconds - start->seconds;
            out->microseconds = end->microseconds - start->microseconds;
        }
    } else {
        out->seconds = 0;
        out->microseconds = 0;
        return 0;
    }
    return 0;
}
