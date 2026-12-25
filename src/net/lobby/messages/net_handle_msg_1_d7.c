#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_d7_callback[];
extern s32 net_msg_1_d7_context[];

/* Handler for message 0xD7 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 208 bytes. */
s32 net_handle_msg_1_d7(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*temp_v1)(s32, s32) = (void (*)(s32, s32))net_msg_1_d7_callback[0];
    if (temp_v1 != 0) {
        temp_v1(message, net_msg_1_d7_context[0]);
    }
    return 0xD0;
}
