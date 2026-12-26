/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001254B8 (NTSC-U func_001254B8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    struct TimerAlarm *previous;
    u8 pad8[8];
    unsigned long start;
    unsigned long elapsed;
    unsigned long interval;
} TimerAlarm;

/* State prefix includes the list head at offset 0x18. */
typedef struct { u8 pad0[0x18]; TimerAlarm *head; } TimerList;
extern TimerList timer_system_state;

/* Inserts a counter into the active list, kept sorted by expiry time (f20 + f10 - f18). */
void *insert_timer_alarm(TimerAlarm *counter)
{
    TimerAlarm *next;
    TimerAlarm *prev;
    unsigned long expiry;
    void *ret;

    prev = 0;
    expiry = counter->interval + counter->start - counter->elapsed;
    next = timer_system_state.head;
    for (;;) {
        if (next == 0) {
            break;
        }
        if (expiry < next->interval + next->start - next->elapsed) {
            break;
        }
        prev = next;
        next = prev->next;
    }
    counter->previous = prev;
    counter->next = next;
    if (next != 0) {
        next->previous = counter;
    }
    ret = &timer_system_state;
    if (prev != 0) {
        prev->next = counter;
    } else {
        timer_system_state.head = counter;
    }
    return ret;
}
