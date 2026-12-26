#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the optional net callback stored at `net_reply_1_39_callback` with the fourth argument and `net_reply_1_39_user_data`, then returns 112. */

typedef void (*net_cb_t)(s32, s32);

extern net_cb_t net_reply_1_39_callback[];
extern s32 net_reply_1_39_user_data[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 112, probably the size of the reply. The callback is the one `net_send_request_1_39`
   registers. */
s32 net_on_reply_1_39(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    net_cb_t cb = net_reply_1_39_callback[0];
    if (cb) {
        cb(reply, net_reply_1_39_user_data[0]);
    }
    return 112;
}
