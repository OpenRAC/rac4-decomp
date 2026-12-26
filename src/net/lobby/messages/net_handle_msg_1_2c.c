#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

// `net_handle_msg_1_2c`: calls the registered callback in `net_msg_1_2c_callback` with the 4th argument and `net_msg_1_2c_context`, then returns 104.
extern void (*net_msg_1_2c_callback[])(s32, s32);
extern s32 net_msg_1_2c_context[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 104, probably the size of the reply. */
s32 net_handle_msg_1_2c(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fn)(s32, s32) = net_msg_1_2c_callback[0];

    if (fn != 0) {
        fn(reply, net_msg_1_2c_context[0]);
    }
    return 104;
}
