/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Alarm_125130 {
    struct Alarm_125130 *next;
    u8 pad4[0x40 - 4];
} Alarm_125130;
typedef struct {
    u64 overflows;
    int handlerId;
    int generation;
    int allocated;
    Alarm_125130 *freeList;
} Timer_125130;
typedef struct TimerEntry_125540 { struct TimerEntry_125540 *next; struct TimerEntry_125540 *previous; } TimerEntry_125540;
extern Timer_125130 timer_system_state;
extern u64 func_0012E320(void);
extern void func_0012DE28(u64);
typedef struct {
    u8 pad0[0x1C];
    volatile s32 activeId; /* volatile: the timer interrupt handler */
} TimerState_125940;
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
extern TimerEntry_125540 *remove_timer_alarm(TimerEntry_125540 *);
extern void *insert_timer_alarm();

/* timer_set_handler_locked: Replace the callback and argument of timerId and recompute the
 * next deadline using interval ticks. A null callback disarms it. Return zero or a negative
 * handle error. */
s32 func_0012E6D0(s32 timerId, u64 interval, s32 callback, s32 argument) {
    KernelTimer *timer;
    TimerState_125940 *state;

    timer = (KernelTimer *)(((u32)timerId >> 10) << 6);
    if (timerId < 0 || (timerId & 0x3FF) != timer->id) {
        return 0x80008002;
    }
    state = (TimerState_125940 *)&timer_system_state;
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
    func_0012DE28(func_0012E320());
    return 0;
}
