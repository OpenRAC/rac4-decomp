#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_5f_callback[];
extern s32 net_msg_1_5f_context[];

/* Handler for message 0x5F of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_5f(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_5f_callback[0] != 0) {
        ((void (*)(s32, s32))net_msg_1_5f_callback[0])(message, net_msg_1_5f_context[0]);
    }
    return 0x1C;
}
