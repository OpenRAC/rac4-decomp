#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_c7_context[];
extern void (*net_msg_1_c7_callback[])(s64, s32);

/* Handler for message 0xC7 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_c7(s32 arg0, s32 arg1, s32 arg2, s64 message) {
    if (net_msg_1_c7_callback[0] != 0) {
        net_msg_1_c7_callback[0](message, net_msg_1_c7_context[0]);
    }
    return 0x1C;
}
