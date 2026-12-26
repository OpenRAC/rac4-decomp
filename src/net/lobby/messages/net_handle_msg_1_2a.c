#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the installed network callback (if any) with the 4th argument and a global value, then returns 112. */
extern void (*net_msg_1_2a_callback[])(s32, s32);
extern s32 net_msg_1_2a_context[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 112, probably the size of the reply. */
s32 net_handle_msg_1_2a(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    if (net_msg_1_2a_callback[0] != 0) {
        net_msg_1_2a_callback[0](reply, net_msg_1_2a_context[0]);
    }
    return 0x70;
}
