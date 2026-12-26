/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct Timer {
    s32 start_time;
    s32 pause_time;
    s32 f8;
    s32 source;
} Timer;

s32 timer_read_clock(s32);
s32 timer_reset(Timer *);
s32 timer_is_paused(Timer *);

/* Resumes a paused timer, shifting its start by the time spent paused; a running timer is
   restarted instead. */
void timer_start(Timer *timer) {
    s32 now = timer_read_clock(timer->source);
    s32 paused_time;
    if (timer_is_paused(timer) != 0) {
        paused_time = now - timer->pause_time;
        timer->start_time += paused_time;
        timer->f8 += paused_time;
        timer->pause_time = 0;
        return;
    }
    timer_reset(timer);
}
