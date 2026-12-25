#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_f0_callback[];
extern s32 net_msg_1_f0_context[];

/* Handler for message 0xF0 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 472 bytes. */
s32 net_handle_msg_1_f0(s32 a0, s32 a1, s32 a2, s32 message) {
    s32 (*f)(s32, s32) = (s32 (*)(s32, s32))net_msg_1_f0_callback[0];
    if (f != 0) {
        f(message, net_msg_1_f0_context[0]);
    }
    return 472;
}
