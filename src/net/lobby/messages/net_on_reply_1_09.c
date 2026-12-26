#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the net callback stored in `net_reply_1_09_callback` with the 4th argument and `net_reply_1_09_user_data`, then returns 0x20. */
extern void (*net_reply_1_09_callback[])(s32, s32);
extern s32 net_reply_1_09_user_data[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 32, probably the size of the reply. The callback is the one `net_send_request_1_09`
   registers. */
s32 net_on_reply_1_09(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = net_reply_1_09_callback[0];

    if (fp) {
        fp(reply, net_reply_1_09_user_data[0]);
    }
    return 0x20;
}
