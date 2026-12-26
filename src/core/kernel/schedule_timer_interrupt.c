/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    u8 pad4[0xC];
    u64 start;
    u64 elapsed;
    u64 interval;
} TimerAlarm;

typedef struct {
    u8 pad0[0x18];
    TimerAlarm *active_list;
    s32 running_id;
} TimerSystem;

extern TimerSystem timer_system_state;
extern void set_timer2_mode(s32);
extern void set_timer2_compare(s32);

/* Sets the timer's next interrupt for the first alarm in the list; alarms less than 0x7333 ticks apart share
   one, which comes 0x7333 ticks from now at the earliest. Does nothing while a callback runs. */
void schedule_timer_interrupt(u64 now) {
    TimerSystem *timers = &timer_system_state;
    TimerAlarm *alarm;
    u64 due;
    u64 next;
    u32 mode;
    u32 clock;

    alarm = timers->active_list;
    if (timers->running_id >= 0) {
        return;
    }
    mode = *(volatile u32 *)0x10001010;
    if (alarm == 0) {
        set_timer2_compare(0);
        set_timer2_mode(mode & ~0x800);
        return;
    }
    due = alarm->interval + alarm->start - alarm->elapsed;
    for (alarm = alarm->next; alarm != 0; alarm = alarm->next) {
        next = alarm->interval + alarm->start - alarm->elapsed;
        if (next < due + 0x7333) {
            due = next;
        } else {
            break;
        }
    }
    clock = mode & 3;
    if ((s64)(due - now) < 0x7333) {
        set_timer2_compare(*(volatile u32 *)0x10001000 + (s32)(0x7333UL >> (clock << 2)));
        set_timer2_mode(mode & ~0x800);
        return;
    }
    set_timer2_mode(mode & ~0x800);
    set_timer2_compare((s32)(due >> (clock << 2)));
}
