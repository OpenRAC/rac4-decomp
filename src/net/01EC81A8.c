/* cflags: @ee32-040921 -O2 -G8 */
#include "common.h"

extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EA97E0(u8 *arg0, s32 arg1);
extern s32 func_01EA9828(u8 *arg0, s32 arg1);
extern s32 func_01EC3460();
extern s32 func_01EC3498();
extern s32 func_01EC5280(s32);
extern s32 func_01EC5618(s32 arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4, s32 arg5);

/* Fills a local buffer from the record at arg1, then calls func_01EC5618 on the object from func_01EC5280 when it exists. */
s32 func_01EC81A8(s32 arg0, u8 *arg1) {
    u8 sp[0x250];
    u8 *cur;
    u8 *nxt;
    s32 var_s0;
    s32 var_t7;
    u8 *obj;

    var_t7 = func_01EC3460();
    if (var_t7 != 0) {
        return var_t7;
    }
    var_s0 = 2;
    obj = (u8 *)func_01EC5280(arg0);
    if (obj != NULL) {
        nxt = sp + 1;
        func_01EA97E0(sp, arg1[0]);
        cur = nxt;
        nxt = sp + 2;
        func_01EA97E0(cur, arg1[4]);
        cur = nxt;
        nxt = sp + 3;
        func_01EA97E0(cur, arg1[8]);
        cur = nxt;
        nxt = sp + 4;
        func_01EA97E0(cur, arg1[0xC]);
        cur = nxt;
        nxt = sp + 6;
        func_01EA9828(cur, *(u16 *)(arg1 + 0x10));
        cur = nxt;
        func_0011A370(cur, *(u8 **)(arg1 + 0x14), *(u16 *)(arg1 + 0x10));
        var_s0 = func_01EC5618(*(s32 *)(obj + 0x9C), 0x31, 0xFFFF, sp, *(u16 *)(arg1 + 0x10) + 6, 0x40);
    }
    func_01EC3498();
    return var_s0;
}
