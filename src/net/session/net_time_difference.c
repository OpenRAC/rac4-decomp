/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u32 f0;
    u32 f4;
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
    if (start->f0 == end->f0) {
        if (start->f4 > end->f4) {
            out->f0 = 0;
            out->f4 = 0;
            return 0;
        }
        out->f0 = 0;
        out->f4 = end->f4 - start->f4;
    } else if (start->f0 < end->f0) {
        if (end->f4 < start->f4) {
            out->f0 = end->f0 - start->f0 - 1;
            out->f4 = 1000000 - (start->f4 - end->f4);
        } else {
            out->f0 = end->f0 - start->f0;
            out->f4 = end->f4 - start->f4;
        }
    } else {
        out->f0 = 0;
        out->f4 = 0;
        return 0;
    }
    return 0;
}
