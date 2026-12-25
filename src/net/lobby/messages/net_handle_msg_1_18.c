#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_18_callback[];
extern s32 net_msg_1_18_context[];

/* Handler for message 0x18 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 32 bytes. */
/* Calls the registered net callback (if any) with the 4th argument and a global value, then returns 0x20. */
s32 net_handle_msg_1_18(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 callback = net_msg_1_18_callback[0];
    s32 first = message;
    if (callback != 0) {
        ((void (*)(s32, s32))callback)(first, net_msg_1_18_context[0]);
    }
    return 0x20;
}
