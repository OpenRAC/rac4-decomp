#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_a0_callback[])(s32, s32);
extern s32 net_msg_1_a0_context[];

/* Handler for message 0xA0 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 68 bytes. */
s32 net_handle_msg_1_a0(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*temp_v1)(s32, s32) = net_msg_1_a0_callback[0];
    if (temp_v1 != 0) {
        temp_v1(message, net_msg_1_a0_context[0]);
    }
    return 0x44;
}
