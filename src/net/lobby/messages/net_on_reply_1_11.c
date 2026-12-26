#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_reply_1_11_callback_short[])(s32, s32);
extern s32 net_reply_1_11_user_data_short[];

// Calls the optional callback stored in `net_reply_1_11_callback_short` with the fourth argument and `net_reply_1_11_user_data_short`[0], then returns 0x1C.
s32 net_on_reply_1_11(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = net_reply_1_11_callback_short[0];

    if (fp) {
        fp(reply, net_reply_1_11_user_data_short[0]);
    }
    return 0x1C;
}
