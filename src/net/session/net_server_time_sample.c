/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_server_clock_advance(s32);
extern void net_server_time_set(s32 a0);
extern void net_latency_low_percentile(void *, s32);
extern s32 net_latency_ready[];
extern s32 net_latency_samples[];

/* Adds half of the round-trip time a0 to a 100-entry latency ring and, when that half is no
   larger than the low percentile of the ring, sets the server time to server_time plus it. Returns 1 if
   the ring is not set up, else 0. */
s32 net_server_time_sample(u32 round_trip, s32 server_time) {
    s32 low[2];
    s32 latency;
    s32 next;
    s32 count;
    s32 *ring;

    if (net_latency_ready[0] == 0) {
        return 1;
    }
    latency = round_trip >> 1;
    ring = net_latency_samples;
    next = ring[0x194 / 4];
    ring[next] = latency;
    next++;
    count = ring[0x190 / 4];
    if ((u32)count < 0x64) {
        ring[0x190 / 4] = count + 1;
    }
    net_latency_low_percentile(low, server_time);
    net_server_clock_advance((s32)&low[1]);
    if (low[0] >= latency) {
        net_server_time_set(server_time + latency);
    }
    if (next >= 0x64) {
        next = 0;
    }
    ring[0x194 / 4] = next;
    return 0;
}
