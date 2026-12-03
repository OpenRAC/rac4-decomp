/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01E9B788(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_01E9B890(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_01E9B8E8(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Writes the header words of a buffer, sends the header, then the body; returns the send status. */
s32 func_01E9B978(void *arg0, s32 *arg1, s32 arg2, u8 *arg3, s32 arg4, s32 arg5, s32 arg6, ...)
{
    s32 len;
    s32 r;

    arg1[1] = arg5;
    arg1[2] = arg6;
    arg1[3] = 0;
    arg1[0] = arg2;
    if (arg2 & 0x80) {
        arg1[3] = *(s32 *)((char *)__builtin_next_arg(arg6) - 8);
    }
    len = func_01E9B8E8(arg0, (s32)arg1, 5, arg4);
    if (len < 0) {
        return len;
    }
    arg1[4] = len;
    if (func_01E9B788(arg0, 6, (s32)arg1, len + 0x14, 0x14) < 0) {
        return -0x21E;
    }
    r = func_01E9B890(arg0, arg3, (s32)arg1, 1, 0x10);
    if (r >= 0) {
        r = arg1[0];
    }
    return r;
}
