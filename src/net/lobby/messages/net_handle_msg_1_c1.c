#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Type1)(s32, s32);

extern Type1 net_msg_1_c1_callback[];
extern s32 net_msg_1_c1_context[];

/* Handler for message 0xC1 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 72 bytes. */
s32 net_handle_msg_1_c1(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    Type1 cb = net_msg_1_c1_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_c1_context[0]);
    }
    return 72;
}
