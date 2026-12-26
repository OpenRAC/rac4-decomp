/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"

typedef struct Timer Timer;
struct Timer {
    s32 start_time;
    char _p4[0x4];
    s32 f8;
    s32 source;
};

s32 timer_read_clock(s32);

/* Restarts a timer from the current time. */
void timer_reset(Timer *timer) {
    s32 now;

    now = timer_read_clock(timer->source);
    timer->f8 = now;
    timer->start_time = now;
}
