/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

extern void *func_0052D728();

/* Takes the record from func_0052D728 and, when there is a destination, copies its words into it; returns 1 when it copied. */
s32 ssl_get_not_after(s32 arg0, void *arg1)
{
    u8 *rec;
    s32 result;

    result = 0;
    rec = func_0052D728();
    if (rec != 0 && arg1 != 0) {
        result = 1;
        *(u64 *)((u8 *)arg1 + 8) = *(u32 *)rec;
        *(s32 *)((u8 *)arg1 + 0x10) = *(s32 *)(rec + 8);
        *(s32 *)arg1 = *(s32 *)(rec + 4);
    }
    return result;
}
