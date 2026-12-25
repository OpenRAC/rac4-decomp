#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_61_callback[])(s32, s32);
extern s32 net_msg_1_61_context[];

/* Handler for message 0x61 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Forwards the fourth argument to the registered net callback, if one is set. */
s32 net_handle_msg_1_61(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_61_callback[0] != 0) {
        net_msg_1_61_callback[0](message, net_msg_1_61_context[0]);
    }
    return 0x1C;
}
