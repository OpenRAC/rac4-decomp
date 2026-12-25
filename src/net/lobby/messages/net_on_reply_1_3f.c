#include "common.h"
#include "names/net.h"

extern s32 D_1BC8A8[];
extern s32 D_1BCAA0[];

/* Calls the optional callback in D_1BCAA0 with the 4th argument and D_1BC8A8, then returns 0x1C. */
s32 net_on_reply_1_3f(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*cb)(s32, s32) = (void (*)(s32, s32))D_1BCAA0[0];
    if (cb != 0) {
        cb(reply, D_1BC8A8[0]);
    }
    return 0x1C;
}
