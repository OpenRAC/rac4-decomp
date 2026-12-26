/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; s32 packets_sent; char _pc[8]; s32 bytes_sent; char _p18[8]; s32 packets_received; char _p24[8]; s32 bytes_received; } RtTrafficStats;
extern RtTrafficStats rt_traffic_stats;
void rt_update_traffic_rates(void);
/* Counts one packet for each nonzero sent or received length, adding the header size to the byte
   total, then updates the rates. */
void rt_count_traffic(s32 sent, s32 received, s32 header_size) {
    if (sent != 0) {
        rt_traffic_stats.packets_sent++;
        rt_traffic_stats.bytes_sent += sent + header_size;
    }
    if (received != 0) {
        rt_traffic_stats.packets_received++;
        rt_traffic_stats.bytes_received += received + header_size;
    }
    rt_update_traffic_rates();
}
