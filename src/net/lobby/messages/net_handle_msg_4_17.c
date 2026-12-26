#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void (*net_msg_4_17_callback[4])(s32, s32);
s32 net_msg_4_17_context[4];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 432, probably the size of the reply. */
/* Calls the network callback in `net_msg_4_17_callback`[0] with the fourth argument and
   `net_msg_4_17_context`[0] when one is registered, then returns 432. */
s32 net_handle_msg_4_17(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    if (net_msg_4_17_callback[0] != 0) {
        net_msg_4_17_callback[0](reply, net_msg_4_17_context[0]);
    }
    return 432;
}
