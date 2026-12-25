/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern void func_01ED5548(void *);
extern s32 D_1BC848[];
extern s32 D_1BCA40[];

/* Calls func_01ED5548 on the sub-object at +0x44 when the word at +0x18 is zero, then the optional handler D_1BCA40; returns 0xC4. */
s32 net_on_reply_1_07(s32 arg0, s32 arg1, s32 arg2, void *reply) {
    u8 *sub;

    sub = (u8 *)reply + 0x44;
    if (*(s32 *)((u8 *)reply + 0x18) == 0) {
        func_01ED5548(sub);
    }
    if (D_1BCA40[0] != 0) {
        ((void (*)(void *, s32))D_1BCA40[0])(reply, D_1BC848[0]);
    }
    return 0xC4;
}
