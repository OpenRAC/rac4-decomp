/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerEntry_125540 { struct TimerEntry_125540 *next; struct TimerEntry_125540 *previous; } TimerEntry_125540;
typedef struct Alarm_12DDE8 {
    struct Alarm_12DDE8 *next;
    u8 pad4[4];
    volatile u32 id; /* volatile: the timer interrupt handler */
    u32 flags;
} Alarm_12DDE8;
typedef struct {
    u64 overflows;
    s32 id;
    s32 generation;
    s32 count;
    Alarm_12DDE8 *freeList;
    u8 pad18[4];
    volatile s32 activeId; /* volatile: the timer interrupt handler */
} KernelTimerState;
extern KernelTimerState timer_system_state;
extern TimerEntry_125540 *remove_timer_alarm(TimerEntry_125540 *);

/* timer_release_locked: Validate timerId, unlink any scheduled timer and recycle its slot.
 * Return zero or an error for a stale ID or an active callback. */
s32 func_0012E4A8(s32 timerId) {
    Alarm_12DDE8 *timer;
    KernelTimerState *state;

    /* The low ten bits carry the tag. Each timer occupies 64 bytes. */
    timer = (Alarm_12DDE8 *)(((u32)timerId >> 10) << 6);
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
