/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct AlarmCallbackEntry {
    struct AlarmCallbackEntry *next;
    volatile int id; /* volatile: the alarm handler, from the timer interrupt */
    s32 (*handler)(s32, s32, s32, void *);
    void *argument;
} AlarmCallbackEntry;
extern AlarmCallbackEntry *alarm_free_list;

/* alarm_dispatch: Call the alarm handler with its public ID, both timer words and the saved
 * argument. Return the requested repeat delay or recycle the alarm and return -1 when the
 * handler returns zero. */
s32 alarm_dispatch(s32 timerId, s32 timeLow, s32 timeHigh, AlarmCallbackEntry *alarm)
{
    s32 delay;

    delay = alarm->handler(((s32)alarm << 4) | (timerId & 0xFE) | 1, timeLow, timeHigh, alarm->argument);
    if (delay == 0) {
        alarm->next = alarm_free_list;
        alarm_free_list = alarm;
        alarm->id = 0;
        return -1;
    }
    return delay;
}
