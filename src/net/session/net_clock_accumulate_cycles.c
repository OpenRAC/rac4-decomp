/* cflags: @ee296 -O2 -G0 -Wa,-G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u32 seconds;
    u32 cycles;
    u32 microseconds;
    u32 previous;
} DmeClockState;
extern DmeClockState net_clock_uptime_state;
extern u8 net_clock_state_ready;
extern u32 net_clock_read_cycle_count(void);
extern s32 net_clock_state_init(void);

/* Accumulate the counter delta at 294912000 cycles per second. Convert
 * remaining cycles to microseconds. Return zero, or 1600 when the timer cannot start. */
s32 net_clock_accumulate_cycles(void) {
    u32 now;
    u32 delta;

    if (!net_clock_state_ready) {
        if (net_clock_state_init()) {
            return 1600;
        }
    }
    now = net_clock_read_cycle_count();
    delta = now - net_clock_uptime_state.previous;
    net_clock_uptime_state.previous = now;
    if (delta) {
        net_clock_uptime_state.cycles += delta;
        while (net_clock_uptime_state.cycles > 294912000) {
            net_clock_uptime_state.seconds++;
            net_clock_uptime_state.cycles -= 294912000;
        }
        net_clock_uptime_state.microseconds = net_clock_uptime_state.cycles * (1000000.0f / 294912000.0f);
    }
    return 0;
}
