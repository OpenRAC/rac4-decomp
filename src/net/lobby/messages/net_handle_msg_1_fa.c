#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_msg_1_fa_callback[])(s32, s32);
extern s32 net_msg_1_fa_context[];

/* Handler for message 0xFA of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_fa(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 (*temp_v1)(s32, s32) = net_msg_1_fa_callback[0];

    if (temp_v1 != 0) {
        temp_v1(message, net_msg_1_fa_context[0]);
    }
    return 0x1C;
}
