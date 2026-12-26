/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct { s32 f0, f4, f8, fC; } ClockState;
extern ClockState net_clock_uptime_state;
extern s32 net_clock_accumulate_cycles(void);

/* Read the clock words after the update succeeds. */
s32 net_clock_get_uptime(s32 *output)
{
    s32 status;
    const ClockState *clock;

    if (output == NULL) {
        return 2;
    }
    {
        status = net_clock_accumulate_cycles();
        clock = &net_clock_uptime_state;
        if (status != 0) {
            return 0x640;
        }
        output[0] = clock->f0;
        output[1] = clock->f8;
    }
    return 0;
}
