/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; s32 f8; char _pc[8]; s32 f14; char _p18[8]; s32 f20; char _p24[8]; s32 f2C; } G;
extern G rt_traffic_stats;
void rt_update_traffic_rates(void);
/* Counts one packet for each nonzero sent or received length, adding the header size to the byte
   total, then updates the rates. */
void rt_count_traffic(s32 sent, s32 received, s32 header_size) {
    if (sent != 0) {
        rt_traffic_stats.f8++;
        rt_traffic_stats.f14 += sent + header_size;
    }
    if (received != 0) {
        rt_traffic_stats.f20++;
        rt_traffic_stats.f2C += received + header_size;
    }
    rt_update_traffic_rates();
}
