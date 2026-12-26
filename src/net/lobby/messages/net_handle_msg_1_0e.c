#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_0e_callback[];
extern s32 net_msg_1_0e_context[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 28, probably the size of the reply. */
/* Calls the network callback registered in `net_msg_1_0e_callback` (if any) with the 4th argument
   and the value from `net_msg_1_0e_context`, then returns 28. */
s32 net_handle_msg_1_0e(s32 a0, s32 a1, s32 a2, s32 reply) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))net_msg_1_0e_callback[0];
    if (fp) {
        fp(reply, net_msg_1_0e_context[0]);
    }
    return 28;
}
