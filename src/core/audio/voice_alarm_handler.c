#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct {
    s32 thread;
    s32 left;
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

extern void kernel_i_wakeup_thread(s32);
extern long timer_usec_to_bus_clock(u32, s32);
extern s32 i_set_alarm(long, s32 (*)(s32, s32, s32, Timer *), Timer *);

/* Alarm handler: wakes the thread and sets the next alarm while some are left. */
s32 voice_alarm_handler(s32 id, s32 clock, s32 count, Timer *timer) {
    if (timer->active != 0) {
        kernel_i_wakeup_thread(timer->thread);
        if (timer->left != 0) {
            timer->left--;
            timer->alarm = i_set_alarm(timer_usec_to_bus_clock(0, 0x411A / timer->rate), voice_alarm_handler, timer);
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
