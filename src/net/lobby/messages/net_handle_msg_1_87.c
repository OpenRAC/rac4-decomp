#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*handler_t)(s32, s32);

extern handler_t net_msg_1_87_callback[];
extern s32 net_msg_1_87_context[];

/* Handler for message 0x87 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 77 bytes. */
s32 net_handle_msg_1_87(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    handler_t handler = net_msg_1_87_callback[0];
    if (handler != 0) {
        handler(message, net_msg_1_87_context[0]);
    }
    return 77;
}
