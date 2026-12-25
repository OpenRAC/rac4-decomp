#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Invokes the registered network callback (if any) with the fourth argument and a global value, then returns 36. */
extern s32 net_msg_1_f2_context[];
extern s32 net_msg_1_f2_callback[];

/* Handler for message 0xF2 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 36 bytes. */
s32 net_handle_msg_1_f2(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 (*fp)(s32, s32) = *(s32 (**)(s32, s32))&net_msg_1_f2_callback[0];
    if (fp != 0) {
        fp(message, net_msg_1_f2_context[0]);
    }
    return 0x24;
}
