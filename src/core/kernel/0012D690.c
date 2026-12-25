/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_00127878();
s32 InitTLBFunctions();
s32 create_system_semaphores();
s32 InitSystemCallTableAddress();
s32 InitExecPS2();
s32 InitAlarm();
s32 init_timer_system(s32);
s32 start_timer_system();
void func_0012EC40(void);

/* Runs the kernel library's startup steps in order: semaphores, system call table, alarms, timer
   system, main thread, ExecPS2 patch and TLB functions. */
void func_0012D690(void) {
    create_system_semaphores();
    InitSystemCallTableAddress();
    InitAlarm();
    init_timer_system(2);
    start_timer_system();
    func_00127878();
    InitExecPS2();
    InitTLBFunctions();
    func_0012EC40();
}
