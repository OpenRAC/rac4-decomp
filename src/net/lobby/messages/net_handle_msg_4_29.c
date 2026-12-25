#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the network callback stored in a global with the fourth argument and a global handle, then returns 28. */
typedef void (*Type1)(s32, s32);

extern Type1 net_msg_4_29_callback[];
extern s32 net_msg_4_29_context[];

/* Handler for message 0x29 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_4_29(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    Type1 cb = net_msg_4_29_callback[0];
    s32 handle = message;
    if (cb != 0) {
        cb(handle, net_msg_4_29_context[0]);
    }
    return 28;
}
