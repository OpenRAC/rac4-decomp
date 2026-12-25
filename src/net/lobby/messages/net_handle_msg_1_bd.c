#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_bd_callback[])(s32, s32);
extern s32 net_msg_1_bd_context[];

/* Handler for message 0xBD of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 512 bytes. */
s32 net_handle_msg_1_bd(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*cb)(s32, s32) = net_msg_1_bd_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_bd_context[0]);
    }
    return 0x200;
}
