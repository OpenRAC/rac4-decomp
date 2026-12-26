/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    struct TimerAlarm *previous;
    s32 id_tag;
    s32 flags;
    u64 start;
    u64 elapsed;
    u64 interval;
    u64 (*handler)(s32, u64, u64, void *, void *);
    void *handler_gp;
    void *handler_arg;
} TimerAlarm;

typedef struct {
    u64 overflow_count;
    s32 f8;
    s32 fC;
    volatile s32 allocated_count; /* volatile: this interrupt handler counts it down */
    TimerAlarm *free_list;
    TimerAlarm *active_list;
    s32 running_id;
} TimerSystem;

extern TimerSystem timer_system_state;
extern void set_timer2_mode(s32);
extern void schedule_timer_interrupt(u64);
extern void *insert_timer_alarm(TimerAlarm *);
extern TimerAlarm *remove_timer_alarm(TimerAlarm *);

/* How often the 16-bit hardware count ran over; interrupts change it. */
static __inline__ u64 overflows(void) {
    volatile u64 *count = &timer_system_state.overflow_count; /* volatile: the timer interrupt counts it up */
    return *count;
}

/* The full time: the overflows above the hardware count, in units of the undivided clock. */
static __inline__ u64 ticks(void) {
    u32 count = *(volatile u32 *)0x10001000;
    u32 mode = *(volatile u32 *)0x10001010;

    if (mode & 0x800) {
        timer_system_state.overflow_count = overflows() + 1;
        set_timer2_mode(mode & 0xFFFFFBFF);
        count = *(volatile u32 *)0x10001000;
    }
    return ((overflows() << 16) | count) << ((mode & 3) << 2);
}

/* Timer interrupt: runs every alarm that is due and puts the periodic ones back in the queue. */
s32 timer_interrupt_handler(s32 cause, void *arg, void *address) {
    TimerAlarm *alarm;
    TimerAlarm *next;
    u64 due;
    u64 now;
    u64 again;

    if (*(volatile u32 *)0x10001010 & 0x400) {
        alarm = timer_system_state.active_list;
        while (alarm != 0) {
            due = alarm->interval + alarm->start - alarm->elapsed;
            now = ticks();
            if (now < due) {
                break;
            }
            next = remove_timer_alarm(alarm);
            now = now + alarm->elapsed - alarm->start;
            timer_system_state.running_id = ((u32)alarm << 4) | alarm->id_tag;
            CpuUseGp(&alarm->handler_gp);
            again = alarm->handler(((u32)alarm << 4) | alarm->id_tag, alarm->interval, now, alarm->handler_arg, address);
            if (again == 0) {
                alarm->flags &= 0xFFFFFFFD;
            } else if (again == -1) {
                alarm->id_tag = 0;
                alarm->flags = 0;
                alarm->next = timer_system_state.free_list;
                timer_system_state.free_list = alarm;
                timer_system_state.allocated_count--;
            } else {
                if (again < 0x3999) {
                    again = 0x3999;
                }
                alarm->interval += again;
                insert_timer_alarm(alarm);
            }
            alarm = next;
        }
    }
    timer_system_state.running_id = -1;
    schedule_timer_interrupt(ticks());
    ticks();
    CpuSync();
    CpuEnableInt();
    return 0;
}
