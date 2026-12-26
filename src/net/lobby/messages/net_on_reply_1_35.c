#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_reply_1_35_user_data_short[];
extern s32 net_reply_1_35_callback_short[];

/* Calls the optional callback in `net_reply_1_35_callback_short` with the 4th argument and `net_reply_1_35_user_data_short`, then returns 0x64. */
s32 net_on_reply_1_35(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*cb)(s32, s32) = (void (*)(s32, s32))net_reply_1_35_callback_short[0];
    if (cb != 0) {
        cb(reply, net_reply_1_35_user_data_short[0]);
    }
    return 0x64;
}
