#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_2e_context[];
extern s32 net_msg_1_2e_callback[];

/* Calls the callback in `net_msg_1_2e_callback` (if set) with the fourth argument and `net_msg_1_2e_context`[0], then returns 332. */
s32 net_handle_msg_1_2e(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))net_msg_1_2e_callback[0];

    if (fp != 0) {
        fp(reply, net_msg_1_2e_context[0]);
    }
    return 332;
}
