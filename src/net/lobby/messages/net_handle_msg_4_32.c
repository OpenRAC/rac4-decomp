#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_4_32_callback[])(s32, s32);
extern s32 net_msg_4_32_context[];

/* Handler for message 0x32 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 52 bytes. */
s32 net_handle_msg_4_32(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*hook)(s32, s32) = net_msg_4_32_callback[0];
    if (hook != 0) {
        hook(message, net_msg_4_32_context[0]);
    }
    return 0x34;
}
