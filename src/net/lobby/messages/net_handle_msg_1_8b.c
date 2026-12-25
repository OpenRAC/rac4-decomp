#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_8b_callback[])(s32, s32);
extern s32 net_msg_1_8b_context[];

/* Handler for message 0x8B of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_8b(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*cb)(s32, s32) = net_msg_1_8b_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_8b_context[0]);
    }
    return 28;
}
