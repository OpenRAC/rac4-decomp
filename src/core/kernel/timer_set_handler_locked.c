/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    u8 pad4[0x40 - 4];
} TimerAlarm;
typedef struct {
    u64 overflows;
    int handlerId;
    int generation;
    int allocated;
    TimerAlarm *freeList;
} TimerSystem;
typedef struct TimerLink { struct TimerLink *next; struct TimerLink *previous; } TimerLink;
extern TimerSystem timer_system_state;
extern u64 get_timer_system_time(void);
extern void schedule_timer_interrupt(u64);
typedef struct {
    u8 pad0[0x1C];
    volatile s32 activeId; /* volatile: the timer interrupt handler */
} TimerActiveView;
typedef struct {
    u8 pad0[8];
    u32 id;
    u32 flags;
    u64 start;
    u64 elapsed;
    u64 time;
    s32 handler;
    void *globalPointer;
    s32 argument;
} KernelTimer;
extern TimerLink *remove_timer_alarm(TimerLink *);
extern void *insert_timer_alarm();

/* timer_set_handler_locked: Replace the callback and argument of timerId and recompute the
 * next deadline using interval ticks. A null callback disarms it. Return zero or a negative
 * handle error. */
s32 timer_set_handler_locked(s32 timerId, u64 interval, s32 callback, s32 argument) {
    KernelTimer *timer;
    TimerActiveView *state;

    timer = (KernelTimer *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = (TimerActiveView *)&timer_system_state;
    if (state->activeId == timerId) {
        return 0x80000010;
    }
    if (timer->flags & 2) {
        remove_timer_alarm(timer);
    }
    timer->handler = callback;
    /* The handler flag is independent of whether the timer is running. */
    if (callback == 0) {
        timer->flags &= ~2;
    } else {
        timer->time = interval;
        timer->flags |= 2;
        CpuStoreGp(&timer->globalPointer);
        timer->argument = argument;
        if (timer->flags & 1) {
            insert_timer_alarm(timer);
        }
    }
    schedule_timer_interrupt(get_timer_system_time());
    return 0;
}
