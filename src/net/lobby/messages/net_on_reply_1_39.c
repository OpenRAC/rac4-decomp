#include "common.h"
#include "names/net.h"

/* Calls the optional net callback stored at D_001BCA94 with the fourth argument and D_001BC89C, then returns 112. */

typedef void (*net_cb_t)(s32, s32);

extern net_cb_t D_001BCA94[];
extern s32 D_001BC89C[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 112, probably the size of the reply. The callback is the one `net_send_request_1_39`
   registers. */
s32 net_on_reply_1_39(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    net_cb_t cb = D_001BCA94[0];
    if (cb) {
        cb(reply, D_001BC89C[0]);
    }
    return 112;
}
