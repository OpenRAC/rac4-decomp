#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_7d_callback[])(s32, s32);
extern s32 net_msg_1_7d_context[];

/* Handler for message 0x7D of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 368 bytes. */
s32 net_handle_msg_1_7d(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*temp_v1)(s32, s32) = net_msg_1_7d_callback[0];
    s32 a = message;
    if (temp_v1 != 0) {
        temp_v1(a, net_msg_1_7d_context[0]);
    }
    return 0x170;
}
