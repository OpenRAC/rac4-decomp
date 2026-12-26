#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_reply_1_2f_user_data_short[];
extern s32 net_reply_1_2f_callback_short[];

/* Calls the callback in `net_reply_1_2f_callback_short` (if set) with the fourth argument and `net_reply_1_2f_user_data_short`[0], then returns 328. */
s32 net_on_reply_1_2f(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))net_reply_1_2f_callback_short[0];

    if (fp != 0) {
        fp(reply, net_reply_1_2f_user_data_short[0]);
    }
    return 328;
}
