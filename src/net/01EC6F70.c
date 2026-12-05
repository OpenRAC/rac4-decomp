/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"

extern s32 func_01EAB270(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern void func_01EAB2A0(void);
extern s32 func_01EC77C0(s32 arg0, s32 arg1, s32 arg2, u32 *arg3);

// Walks a buffer in steps of the length func_01EC77C0 reports, checking each step against the limit; returns 0 on success.
s32 func_01EC6F70(s32 arg0, s32 arg1, s32 arg2, u32 arg3) {
    u32 buf[4];
    s32 sp10;
    u32 sp14;
    s32 cursor;
    s32 remaining;
    s32 result;

    remaining = arg2;
    cursor = arg1;
    sp14 = 0;
    sp10 = 0;
    ((void (*)(void *, s32, s32, u32))func_01EAB270)(buf, arg1, arg2, arg3);
    do {
        result = func_01EC77C0(arg0, cursor, remaining, (u32 *)&sp10);
        if (result != 0) {
            return result;
        }
        remaining -= sp10;
        cursor += sp10;
        ((void (*)(void *, u32 *))func_01EAB2A0)(buf, (u32 *)&sp14);
        if (arg3 < sp14) {
            return 0xCB25;
        }
    } while (remaining != 0);
    return 0;
}
