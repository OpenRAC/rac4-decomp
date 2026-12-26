/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerLink { struct TimerLink *next; struct TimerLink *previous; } TimerLink;
typedef struct TimerAlarm {
    struct TimerAlarm *next;
    u8 pad4[4];
    volatile u32 id; /* volatile: the timer interrupt handler */
    u32 flags;
} TimerAlarm;
typedef struct {
    u64 overflows;
    s32 id;
    s32 generation;
    s32 count;
    TimerAlarm *freeList;
    u8 pad18[4];
    volatile s32 activeId; /* volatile: the timer interrupt handler */
} KernelTimerState;
extern KernelTimerState timer_system_state;
extern TimerLink *remove_timer_alarm(TimerLink *);

/* timer_release_locked: Validate timerId, unlink any scheduled timer and recycle its slot.
 * Return zero or an error for a stale ID or an active callback. */
s32 timer_release_locked(s32 timerId) {
    TimerAlarm *timer;
    KernelTimerState *state;

    /* The low ten bits carry the tag. Each timer occupies 64 bytes. */
    timer = (TimerAlarm *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = &timer_system_state;
    if (state->activeId == timerId) {
        return 0x80000010;
    }
    if (timer->flags & 2) {
        remove_timer_alarm(timer);
    }
    timer->id = 0;
    timer->flags = 0;
    timer->next = state->freeList;
    state->freeList = timer;
    state->count--;
    return 0;
}
