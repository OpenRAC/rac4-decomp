/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 rt_traffic_stats[];
extern void net_clock_ms_since(void *, u32 *);
extern void rt_sample_traffic_counter(void *, u32);
extern void net_clock_get(void *);
/* Once more than a second has passed, samples all four traffic rates and restarts the timer. */
void rt_update_traffic_rates(void) {
    u8 *stats = rt_traffic_stats;
    u32 elapsed_ms;
    net_clock_ms_since(stats, &elapsed_ms);
    if (elapsed_ms >= 0x3E9) {
        rt_sample_traffic_counter(stats + 0x8, elapsed_ms);
        rt_sample_traffic_counter(stats + 0x14, elapsed_ms);
        rt_sample_traffic_counter(stats + 0x20, elapsed_ms);
        rt_sample_traffic_counter(stats + 0x2C, elapsed_ms);
        net_clock_get(stats);
    }
}
