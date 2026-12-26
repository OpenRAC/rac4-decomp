/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125290 (NTSC-U func_00125290, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void set_timer2_mode(int);
extern s32 get_timer_system_time(void);
extern void schedule_timer_interrupt(s32);

/* Starts timer 2 and schedules the next timer interrupt. Returns 1 if it was already counting,
   else 0. */
s32 start_timer_system(void) {
    s32 interrupts_were_on = disable_interrupts();
    u32 mode = *(volatile u32 *)0x10001010;

    if (mode & 0x80) {
        if (interrupts_were_on != 0) {
            enable_interrupts();
        }
        return 1;
    }
    set_timer2_mode((int)((mode & 0xFFFFF3FF) | 0x80));
    schedule_timer_interrupt(get_timer_system_time());
    if (interrupts_were_on != 0) {
        enable_interrupts();
    }
    return 0;
}
