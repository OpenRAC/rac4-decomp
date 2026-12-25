#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_d5_callback[])(s32, s32);
extern s32 net_msg_1_d5_context[];

/* Handler for message 0xD5 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 36 bytes. */
/* Calls the net callback (if one is registered) with the fourth argument and a global value, then returns 36. */
s32 net_handle_msg_1_d5(s32 a0, s32 a1, s32 a2, s32 message) {
    void (*fp)(s32, s32) = net_msg_1_d5_callback[0];
    s32 v = message;
    if (fp != 0) {
        fp(v, net_msg_1_d5_context[0]);
    }
    return 0x24;
}
