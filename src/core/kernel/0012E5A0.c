/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Alarm_12DEE0 {
    struct Alarm_12DEE0 *next;
    u8 pad4[4];
    volatile u32 id; /* volatile: the timer interrupt handler */
    u32 flags;
    u64 start;
} Alarm_12DEE0;
typedef struct {
    u64 overflows;
    s32 id;
    s32 generation;
    s32 count;
    Alarm_12DEE0 *freeList;
    u8 pad18[4];
    volatile s32 activeId; /* volatile: the timer interrupt handler */
} Timer_12DEE0;
extern Timer_12DEE0 timer_system_state;
extern u64 func_0012E320(void);
extern void *insert_timer_alarm();
extern void func_0012DE28(u64);

/* timer_start_locked: Record the start time for timerId and enqueue it if a handler is
 * present. Return one if running, zero on start or a negative handle error. */
s32 func_0012E5A0(s32 timerId) {
    Alarm_12DEE0 *timer;
    Timer_12DEE0 *state;
    u64 now;

    timer = (Alarm_12DEE0 *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = &timer_system_state;
    if (state->activeId == timerId) {
        return 0x80000010;
    }
    if (timer->flags & 1) {
        return 1;
    }
    now = func_0012E320();
    timer->start = now;
    timer->flags |= 1;
    /* Bit zero marks a running timer. Bit one marks an installed handler. */
    if (timer->flags & 2) {
        insert_timer_alarm(timer);
        func_0012DE28(now);
    }
    return 0;
}
