#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
s32 D_00220B10 = 0;

/* Stores func_0012FEB0(`timer_get_ticks`(), 0x24000) + 1000 into a global. */
void mp_lobby_refresh_deadline_start(void) {
    D_00220B10 = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) + 0x3E8;
}
