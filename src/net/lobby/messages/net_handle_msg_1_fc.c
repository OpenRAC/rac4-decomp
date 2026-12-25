#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*net_callback_t)(s32, s32);

extern net_callback_t net_msg_1_fc_callback[];
extern s32 net_msg_1_fc_context[];

/* Handler for message 0xFC of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Loads the registered network callback and, if set, calls it with $a3 and the global `net_msg_1_fc_context`, then returns the event id 28. */
s32 net_handle_msg_1_fc(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    net_callback_t handler = net_msg_1_fc_callback[0];
    if (handler != 0) {
        handler(message, net_msg_1_fc_context[0]);
    }
    return 28;
}
