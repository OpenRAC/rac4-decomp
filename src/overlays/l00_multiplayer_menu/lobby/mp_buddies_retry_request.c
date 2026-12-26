#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 mp_buddies_request(void *);

/* Once the value at 0xC lags the func_0012FEB0 timer by 0x3A99, clears the flag at 8 and runs `mp_buddies_request`; else 1. */
s32 mp_buddies_retry_request(void *arg0) {
    s32 d;

    if (*(u8 *)arg0 != 0) {
        if (*(u8 *)((u8 *)arg0 + 8) == 0) {
            d = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            if (d - *(s32 *)((u8 *)arg0 + 0xC) >= 0x3A99) {
                *(u8 *)((u8 *)arg0 + 8) = 0;
                return mp_buddies_request(arg0);
            }
        }
    }
    return 1;
}
