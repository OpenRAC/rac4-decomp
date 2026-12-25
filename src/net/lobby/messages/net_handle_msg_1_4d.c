#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_4d_callback[])(s32, s32);
extern s32 net_msg_1_4d_context[];

/* Handler for message 0x4D of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 1036 bytes. */
s32 net_handle_msg_1_4d(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_4d_callback[0] != 0) {
        net_msg_1_4d_callback[0](message, net_msg_1_4d_context[0]);
    }
    return 0x40C;
}
