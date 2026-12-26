#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_3e_callback[])(s32, s32);
extern s32 net_msg_1_3e_context[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 72, probably the size of the reply. */
/* Calls the network callback registered in `net_msg_1_3e_callback` with the last argument and `net_msg_1_3e_context`, then returns 0x48. */
s32 net_handle_msg_1_3e(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*cb)(s32, s32) = net_msg_1_3e_callback[0];
    if (cb != 0) {
        cb(reply, net_msg_1_3e_context[0]);
    }
    return 0x48;
}
