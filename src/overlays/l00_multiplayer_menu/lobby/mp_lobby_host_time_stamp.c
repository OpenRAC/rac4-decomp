/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 D_003B175C[];

/* Stores the current time in milliseconds as the host slot's last-heard time. */
void mp_lobby_host_time_stamp(void) {
    D_003B175C[0] = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
}
