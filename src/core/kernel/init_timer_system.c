/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125130 (NTSC-U func_00125130, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct TimerAlarm {
    struct TimerAlarm *next;
    u8 pad4[0x40 - 4];
} TimerAlarm;
typedef struct {
    u64 overflow_count;
    int id;
    int fC;
    int allocated_count;
    TimerAlarm *free_list;
} TimerSystem;
extern TimerSystem timer_system_state;
extern TimerAlarm timer_counter_pool[];
extern s32 libc_memset();
extern void init_alarm_pool(void);
extern int add_intc_handler_arg(int var1, void *var2, int f0, void *arg);
extern int enable_intc_safe(int var1);
extern void set_timer2_count(int n);
extern void set_timer2_mode(int n);
extern void set_timer2_compare(int n);
extern int timer_interrupt_handler();
int disable_interrupts(void);
int enable_interrupts(void);

/* Initializes the software timer system: builds the free list of 128 counters, installs the
   timer 2 interrupt handler and configures timer 2 with the given clock bits. Returns 0 or an
   error code. */
int init_timer_system(int clock_mode)
{
    int i;
    int handler_id;
    int interrupts_were_on;
    u32 mode;

    if (timer_system_state.id >= 0) {
        return 0x80008001;
    }
    timer_system_state.overflow_count = 0;
    timer_system_state.allocated_count = 0;
    libc_memset(timer_counter_pool, 0, 0x2000);
    timer_system_state.free_list = timer_counter_pool;
    for (i = 0x7F; i >= 0; i--) {
        timer_counter_pool[i].next = &timer_counter_pool[i + 1];
    }
    timer_counter_pool[0x7F].next = 0;
    init_alarm_pool();
    handler_id = add_intc_handler_arg(0xB, timer_interrupt_handler, 0, 0);
    if (handler_id < 0) {
        return 0x80009021;
    }
    timer_system_state.id = handler_id;
    interrupts_were_on = disable_interrupts();
    mode = *(volatile u32 *)0x10001010;
    mode = (mode & ~3) | clock_mode;
    mode |= 0x300;
    if (!(mode & 0x80)) {
        set_timer2_count(0);
        mode |= 0xC80;
        set_timer2_compare(0xFFFF);
    }
    set_timer2_mode(mode);
    enable_intc_safe(0xB);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return 0;
}
