/* cflags: @ee296 -O2 -G0 -fno-align-jumps */
#include "common.h"
#include "names/net.h"

typedef struct Timer {
    s32 start_time;
    s32 pause_time;
    s32 f8;
    s32 source;
} Timer;

void timer_start(Timer *arg0);

/* Initializes a timer that starts out paused, and resumes it when start_now is non-zero. */
Timer *timer_construct(Timer *timer, s32 start_now) {
    timer->source = 0;
    timer->pause_time = 1;
    timer->f8 = 1;
    timer->start_time = 1;
    if (start_now != 0) {
        timer_start(timer);
    }

}
