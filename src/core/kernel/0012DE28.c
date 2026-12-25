/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    struct Type1 *f0;
    u8 pad4[0xC];
    u64 f10;
    u64 f18;
    u64 f20;
} Type1;

typedef struct {
    u8 pad0[0x18];
    Type1 *f18;
    s32 f1C;
} Type2;

extern Type2 timer_system_state;
extern void func_0012DC10(s32);
extern void set_timer2_compare(s32);

/* Sets the timer's next interrupt for the first alarm in the list; alarms less than 0x7333 ticks apart share
   one, which comes 0x7333 ticks from now at the earliest. Does nothing while a callback runs. */
void func_0012DE28(u64 now) {
    Type2 *timers = &timer_system_state;
    Type1 *alarm;
    u64 due;
    u64 next;
    u32 mode;
    u32 clock;

    alarm = timers->f18;
    if (timers->f1C >= 0) {
        return;
    }
    mode = *(volatile u32 *)0x10001010;
    if (alarm == 0) {
        set_timer2_compare(0);
        func_0012DC10(mode & ~0x800);
        return;
    }
    due = alarm->f20 + alarm->f10 - alarm->f18;
    for (alarm = alarm->f0; alarm != 0; alarm = alarm->f0) {
        next = alarm->f20 + alarm->f10 - alarm->f18;
        if (next < due + 0x7333) {
            due = next;
        } else {
            break;
        }
    }
    clock = mode & 3;
    if ((s64)(due - now) < 0x7333) {
        set_timer2_compare(*(volatile u32 *)0x10001000 + (s32)(0x7333UL >> (clock << 2)));
        func_0012DC10(mode & ~0x800);
        return;
    }
    func_0012DC10(mode & ~0x800);
    set_timer2_compare((s32)(due >> (clock << 2)));
}
