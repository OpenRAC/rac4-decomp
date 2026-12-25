#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Invokes the registered network callback (if any) with the fourth argument and a global value, then returns 28. */
extern s32 net_msg_1_cf_context_short[];
extern s32 net_msg_1_cf_callback_short[];

/* Handler for message 0x0C of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_4_0c(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 (*fp)(s32, s32) = *(s32 (**)(s32, s32))&net_msg_1_cf_callback_short[0];
    if (fp != 0) {
        fp(message, net_msg_1_cf_context_short[0]);
    }
    return 0x1C;
}
