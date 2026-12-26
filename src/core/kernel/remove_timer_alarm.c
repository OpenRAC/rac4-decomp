/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125540 (NTSC-U func_00125540, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerAlarm { struct TimerAlarm *next; struct TimerAlarm *previous; } TimerAlarm;
extern TimerAlarm *timer_alarm_active_head[];
/* Unlinks a counter from the active list and returns the one that followed it. */
TimerAlarm *remove_timer_alarm(TimerAlarm *counter) {
    TimerAlarm *next = counter->next;
    if (counter->previous != 0) {
        counter->previous->next = next;
    } else {
        timer_alarm_active_head[0] = next;
    }
    if (next != 0) {
        next->previous = counter->previous;
    }
    counter->previous = 0;
    return next;
}
