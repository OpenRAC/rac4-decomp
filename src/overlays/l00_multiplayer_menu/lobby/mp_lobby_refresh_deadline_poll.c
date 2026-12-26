#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_L00_0070D1A0(void);
s32 D_00220B10 = 0;

// If the stored deadline is set and has passed, run the expiry handler and clear it.
void mp_lobby_refresh_deadline_poll(void) {
    s32 now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    if (D_00220B10 != -1 && D_00220B10 < now) {
        func_L00_0070D1A0();
        D_00220B10 = -1;
    }
}
