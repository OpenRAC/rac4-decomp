#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_9e_context[];
extern void (*net_msg_1_9e_callback[])(s64, s32);

/* Handler for message 0x9E of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 32 bytes. */
s32 net_handle_msg_1_9e(s32 arg0, s32 arg1, s32 arg2, s64 message) {
    if (net_msg_1_9e_callback[0] != 0) {
        net_msg_1_9e_callback[0](message, net_msg_1_9e_context[0]);
    }
    return 0x20;
}
