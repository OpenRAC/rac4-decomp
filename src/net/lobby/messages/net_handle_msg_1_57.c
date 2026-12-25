#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_msg_1_57_callback[])(s32, s32);
extern s32 net_msg_1_57_context[];

/* Handler for message 0x57 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_57(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 (*hook)(s32, s32) = net_msg_1_57_callback[0];

    if (hook != 0) {
        hook(message, net_msg_1_57_context[0]);
    }

    return 28;
}
