#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*net_callback_t)(s32, s32);

extern net_callback_t net_msg_1_b1_callback[];
extern s32 net_msg_1_b1_context[];

/* Handler for message 0xB1 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Dispatches the fourth argument to the registered network callback together with the current session id, then returns 0x1C. */
s32 net_handle_msg_1_b1(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    net_callback_t callback = net_msg_1_b1_callback[0];
    if (callback != 0) {
        callback(message, net_msg_1_b1_context[0]);
    }
    return 0x1C;
}
