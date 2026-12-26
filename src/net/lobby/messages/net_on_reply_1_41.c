#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_reply_1_41_callback[];
extern s32 net_reply_1_41_user_data[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 28, probably the size of the reply. The callback is the one `net_send_request_1_41`
   registers. */
/* Calls the registered net callback (if any) with the fourth argument and a global value, then returns 28. */
s32 net_on_reply_1_41(s32 a, s32 b, s32 c, s64 reply) {
    if (net_reply_1_41_callback[0] != 0) {
        ((void (*)(s64, s32))net_reply_1_41_callback[0])(reply, net_reply_1_41_user_data[0]);
    }
    return 28;
}
