#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64 arg0, s64 arg1);
extern s32 mp_lobby_host_time[];

// Compare the frame counter returned by the timer against the stored value and
// report whether fewer than 0x3E81 frames have elapsed.
s32 mp_lobby_host_timed_out(void) {
    return ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - mp_lobby_host_time[0]) >= 0x3E81;
}
