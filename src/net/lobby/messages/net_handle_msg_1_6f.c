#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the registered network callback with the fourth argument and the net global when one is set, then returns 28. */
extern s32 net_msg_1_6f_callback[];
extern s32 net_msg_1_6f_context[];

typedef void (*net_cb_t)(s32, s32);

/* Handler for message 0x6F of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_6f(s32 a0, s32 a1, s32 a2, s32 message) {
    net_cb_t cb = (net_cb_t)net_msg_1_6f_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_6f_context[0]);
    }
    return 28;
}
