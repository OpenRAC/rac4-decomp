#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_reply_4_2f_callback[];
extern s32 net_reply_4_2f_user_data[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 32, probably the size of the reply. The callback is the one `net_send_request_4_2f`
   registers. */
/* Calls the callback registered at `net_reply_4_2f_callback` (if any) with the fourth argument and `net_reply_4_2f_user_data`, then returns 32. */
s32 net_on_reply_4_2f(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))net_reply_4_2f_callback[0];

    if (fp != 0) {
        fp(reply, net_reply_4_2f_user_data[0]);
    }
    return 0x20;
}
