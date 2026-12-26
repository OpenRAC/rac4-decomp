/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 top_thread_init();
s32 InitTLBFunctions();
s32 create_system_semaphores();
s32 InitSystemCallTableAddress();
s32 InitExecPS2();
s32 InitAlarm();
s32 init_timer_system(s32);
s32 start_timer_system();
void iop_reset_events_clear(void);

/* Runs the kernel library's startup steps in order: semaphores, system call table, alarms, timer
   system, main thread, ExecPS2 patch and TLB functions. */
void init_kernel_services(void) {
    create_system_semaphores();
    InitSystemCallTableAddress();
    InitAlarm();
    init_timer_system(2);
    start_timer_system();
    top_thread_init();
    InitExecPS2();
    InitTLBFunctions();
    iop_reset_events_clear();
}
