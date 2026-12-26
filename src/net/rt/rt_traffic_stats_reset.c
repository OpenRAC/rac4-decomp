/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
} ClockStamp;

extern s32 rt_traffic_stats_short[];
extern s32 rt_traffic_stats_start_time[];
extern s32 net_clock_get();

/* Clear the eleven words of the global record, let the reset pass run and copy
   its first 8 bytes to the second record. */
void rt_traffic_stats_reset(void)
{
    s32 *p = rt_traffic_stats_short;

    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    net_clock_get(p);
    *(ClockStamp *)rt_traffic_stats_start_time = *(ClockStamp *)p;
}
