#include "common.h"
#include "cpu.h"

typedef struct {
    s32 thread;
    s32 left;
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

extern void func_00127968(s32);
extern long func_0012E848(u32, s32);
extern s32 func_0012EAA8(long, s32 (*)(s32, s32, s32, Timer *), Timer *);

/* Alarm handler: wakes the thread and sets the next alarm while some are left. */
s32 func_001618B0(s32 id, s32 clock, s32 count, Timer *timer) {
    if (timer->active != 0) {
        func_00127968(timer->thread);
        if (timer->left != 0) {
            timer->left--;
            timer->alarm = func_0012EAA8(func_0012E848(0, 0x411A / timer->rate), func_001618B0, timer);
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
