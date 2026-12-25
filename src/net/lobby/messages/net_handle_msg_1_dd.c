#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_dd_callback[])(s32, s32);
extern s32 net_msg_1_dd_context[];

/* Handler for message 0xDD of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 208 bytes. */
s32 net_handle_msg_1_dd(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*callback)(s32, s32) = net_msg_1_dd_callback[0];
    s32 value = message;

    if (callback != 0) {
        callback(value, net_msg_1_dd_context[0]);
    }

    return 0xD0;
}
