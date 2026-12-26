/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char pad0[0x48]; u32 round_trip_spread_us; u32 round_trip_mean_us; u32 max_round_trip_ms; u32 min_round_trip_ms; u32 resend_delay_ms; } Link;

extern s32 net_clock_us_since(void *, void *);

/* Updates the smoothed round trip time, its spread, its limits and the resend time from the age of a time stamp. */
s32 net_conn_update_round_trip(Link *link, void *stamp) {
    u32 stamped;
    u32 age;
    s32 quarter;
    u32 mean;
    u32 spread;
    u32 limit;
    u32 step;
    register u32 scaled __asm__("$5"); /* FAKEMATCH: a pin; local-alloc serves the sign test of gap / 4 first and gives it $a1, scaled would get $a2. */
    u32 wide;
    u32 part;
    s32 gap;

    if (link == NULL) {
        return 2;
    }
    net_clock_us_since(stamp, &stamped);
    age = stamped;
    mean = link->round_trip_mean_us;
    spread = link->round_trip_spread_us;
    gap = mean - age;
    gap = __builtin_abs(gap);
    scaled = mean * 7;
    wide = spread * 3 >> 2;
    part = age >> 3;
    quarter = gap / 4;
    step = scaled >> 3;
    if (age < link->min_round_trip_ms) {
        link->min_round_trip_ms = age / 1000;
    }
    if (age > link->max_round_trip_ms) {
        link->max_round_trip_ms = age / 1000;
    }
    if (mean == 0) {
        mean = age;
        spread = mean >> 1;
    } else {
        spread = wide + quarter;
        mean = step + part;
    }
    limit = spread * 4;
    if (limit < 16) {
        limit = 16;
    }
    link->resend_delay_ms = (mean + limit) / 1000;
    link->round_trip_mean_us = mean;
    link->round_trip_spread_us = spread;
    return 0;
}
