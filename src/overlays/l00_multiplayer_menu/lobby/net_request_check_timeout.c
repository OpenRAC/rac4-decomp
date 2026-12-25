#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 net_get_last_result(void);

/* Checks the pending network request: returns 0 and records error 8 if check_result is set and the
   library reports a failure, or error 2 if the request's time limit has passed; else returns 1. */
s32 net_request_check_timeout(u8 *lobby, s32 check_result)
{
    s32 ok;
    s32 error;
    s32 result;
    s32 now;

    ok = 1;
    result = net_get_last_result();
    if (check_result != 0 && result != 0) {
        error = 8;
        goto block6;
    }
    if (lobby[0] != 0 && *(s32 *)(lobby + 8) != 0 && *(s32 *)(lobby + 0xC) > 0) {
        now = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        if (*(s32 *)(lobby + 0xC) < now - *(s32 *)(lobby + 8)) {
            error = 2;
            goto block6;
        }
    }
    goto done;
block6:
    *(s32 *)(lobby + 0x10) = error;
    if (*(s32 *)(lobby + 0x14) == 0) {
        *(s32 *)(lobby + 0x14) = error;
    }
    ok = 0;
done:
    return ok;
}
