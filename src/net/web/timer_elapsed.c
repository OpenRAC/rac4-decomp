/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Timer Timer;
struct Timer {
    s32 start_time;
    s32 pause_time;
    char _p8[0x4];
    s32 source;
};

s32 timer_read_clock(s32);
s32 timer_reset(void *);
s32 timer_is_paused();

/* Returns the time elapsed since the timer started, frozen while paused. A negative result also
   restarts the timer. */
s32 timer_elapsed(Timer *timer) {
    s32 elapsed;
    s32 now;

    if (timer_is_paused() != 0) {
        now = timer->pause_time;
    } else {
        now = timer_read_clock(timer->source);
    }
    elapsed = now - timer->start_time;
    if (elapsed < 0) {
        timer_reset(timer);
    }
    return elapsed;
}
