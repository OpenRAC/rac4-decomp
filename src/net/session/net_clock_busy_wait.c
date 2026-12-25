/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 net_clock_get(void *arg0);
extern s32 net_clock_elapsed_ms(void *arg0, s32 *arg1);

/* Busy-waits for arg0 milliseconds. Returns 0 or a clock error. */
s32 net_clock_busy_wait(u32 wait_ms) {
    s32 start[4];
    s32 elapsed_ms = 0;
    s32 error = net_clock_get(start);

    if (error != 0)
        return error;
    while (elapsed_ms < wait_ms) {
        error = net_clock_elapsed_ms(start, &elapsed_ms);
        if (error != 0)
            return error;
    }
    return 0;
}
