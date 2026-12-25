#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_6b_callback[])(s32, s32);
extern s32 net_msg_1_6b_context[];

/* Handler for message 0x6B of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_6b(s32 a0, s32 a1, s32 a2, s32 message) {
    if (net_msg_1_6b_callback[0] != 0) {
        net_msg_1_6b_callback[0](message, net_msg_1_6b_context[0]);
    }
    return 28;
}
