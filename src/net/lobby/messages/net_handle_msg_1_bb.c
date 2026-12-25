#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_bb_callback[])(u32, u32);
extern u32 net_msg_1_bb_context[];

/* Handler for message 0xBB of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 512 bytes. */
/* Calls the registered net handler with the event id and the stored parameter, then returns 0x200. */
s32 net_handle_msg_1_bb(s32 arg0, s32 arg1, s32 arg2, u32 message) {
    void (*handler)(u32, u32) = net_msg_1_bb_callback[0];
    if (handler != 0) {
        handler(message, net_msg_1_bb_context[0]);
    }
    return 0x200;
}
