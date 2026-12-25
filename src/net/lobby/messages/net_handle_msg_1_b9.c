#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_b9_callback[];
extern s32 net_msg_1_b9_context[];

/* Handler for message 0xB9 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 200 bytes. */
s32 net_handle_msg_1_b9(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 (*fp)(s32, s32) = (s32 (*)(s32, s32))net_msg_1_b9_callback[0];
    if (fp != 0) {
        fp(message, net_msg_1_b9_context[0]);
    }
    return 200;
}
