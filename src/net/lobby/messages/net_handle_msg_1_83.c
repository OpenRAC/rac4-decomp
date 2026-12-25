#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_83_callback[])(s32, s32);
extern s32 net_msg_1_83_context[];

/* Handler for message 0x83 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 452 bytes. */
s32 net_handle_msg_1_83(s32 param0, s32 param1, s32 param2, s32 message) {
    void (*hook)(s32, s32) = net_msg_1_83_callback[0];
    if (hook != 0) {
        hook(message, net_msg_1_83_context[0]);
    }
    return 452;
}
