/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u32 net_latency_samples[];

/* Sorts a copy of the latency ring and stores in *out_latency its entry at one twentieth of the sample
   count (at least index 1). Returns 0. */
s32 net_latency_low_percentile(s32 *out_latency) {
    u32 sorted[100];
    u32 *src;
    u32 a;
    u32 b;
    s32 i;
    s32 j;
    s32 percentile_index;
    s32 pick;

    i = 0;
    src = net_latency_samples;
    do {
        sorted[i] = *(u32 *)(((i) << 2) + (u32)src);
        i++;
    } while (i < 100);
    for (i = net_latency_samples[100] - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            a = sorted[j];
            b = sorted[j + 1];
            if (b < a) {
                sorted[j] = b;
                sorted[j + 1] = a;
            }
        }
    }
    pick = 1;
    percentile_index = net_latency_samples[100] / 20;
    if (percentile_index > 0)
        pick = percentile_index;
    *out_latency = sorted[pick];
    return 0;
}
