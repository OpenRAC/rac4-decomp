#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_4_26_callback[])(s32, s32);
extern s32 net_msg_4_26_context[];

/* Handler for message 0x26 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 44 bytes. */
s32 net_handle_msg_4_26(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*callback)(s32, s32) = net_msg_4_26_callback[0];
    s32 handle = message;

    if (callback != 0) {
        callback(handle, net_msg_4_26_context[0]);
    }
    return 44;
}
