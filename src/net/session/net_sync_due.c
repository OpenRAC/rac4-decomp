/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 net_sync_stamp[];
extern u32 net_sync_interval_ms;
extern void net_clock_get_ms_since(void *, u32 *);
extern void net_clock_get(void *);
/* Sets *out_due to 1 and restarts the timer when the sync interval has passed since the last time,
   else sets it to 0. */
void net_sync_due(s32 *out_due) {
    u32 elapsed_ms;
    *out_due = 0;
    net_clock_get_ms_since(net_sync_stamp, &elapsed_ms);
    if (elapsed_ms >= net_sync_interval_ms) {
        *out_due = 1;
        net_clock_get(net_sync_stamp);
    }
}
