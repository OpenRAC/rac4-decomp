/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"

extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EC3460();
extern s32 func_01EC3498();
extern s32 func_01EC5280();
extern s32 func_01EC5618(s32, s32, s32, void *, s32, s32);

/* Sends a packet carrying arg2 and the low 16 bits of arg1 through the object found by func_01EC5280; returns the send result, 2 without an object, or func_01EC3460's failure. */
s32 func_01EC7B30(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;
    s32 res;
    u8 *p;
    u8 buf[16];

    ret = func_01EC3460();
    if (ret != 0) {
        return ret;
    }
    res = 2;
    p = (u8 *)func_01EC5280(arg0);
    if (p != 0) {
        buf[0] = arg2;
        func_01EA9828(buf + 1, arg1 & 0xFFFF);
        res = func_01EC5618(*(s32 *)(p + 0x9C), 0x27, 0xFFFF, buf, 3, 0);
    }
    func_01EC3498();
    return res;
}
