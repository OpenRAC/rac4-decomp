#include "common.h"
#include "names/net.h"

/* Calls the net callback stored in D_001BCA48 with the 4th argument and D_001BC850, then returns 0x20. */
extern void (*D_001BCA48[])(s32, s32);
extern s32 D_001BC850[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 32, probably the size of the reply. The callback is the one `net_send_request_1_09`
   registers. */
s32 net_on_reply_1_09(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = D_001BCA48[0];

    if (fp) {
        fp(reply, D_001BC850[0]);
    }
    return 0x20;
}
