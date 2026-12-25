#include "common.h"
#include "names/net.h"

extern s32 D_001BCA6C[];
extern s32 D_001BC874[];

/* Reply handler: passes reply and the stored user_data to the callback, when one is registered,
   and returns 32, probably the size of the reply. The callback is the one `net_send_request_4_2f`
   registers. */
/* Calls the callback registered at D_001BCA6C (if any) with the fourth argument and D_001BC874, then returns 32. */
s32 net_on_reply_4_2f(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))D_001BCA6C[0];

    if (fp != 0) {
        fp(reply, D_001BC874[0]);
    }
    return 0x20;
}
