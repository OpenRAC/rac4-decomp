#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_85_callback[];
extern s32 net_msg_1_85_context[];

typedef void (*net_cb_t)(s32, s32);

/* Handler for message 0x85 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Calls the registered network callback, if any, with the 4th argument and a global value, then returns 28. */
s32 net_handle_msg_1_85(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    net_cb_t cb = (net_cb_t)net_msg_1_85_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_85_context[0]);
    }
    return 28;
}
