/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0, f4, f8, last_cycle_count; } NetClockState;
extern u8 net_clock_state_ready;
extern NetClockState net_clock_uptime_state;
s32 net_clock_read_cycle_count(void);
/* On the first call clears the three words at `net_clock_uptime_state` and stores the result of `net_clock_read_cycle_count`
   in the fourth. Returns 0. */
s32 net_clock_state_init(void) {
    if (net_clock_state_ready == 0) {
        net_clock_uptime_state.f0 = 0;
        net_clock_uptime_state.f4 = 0;
        net_clock_uptime_state.f8 = 0;
        net_clock_uptime_state.last_cycle_count = net_clock_read_cycle_count();
        net_clock_state_ready = 1;
    }
    return 0;
}
