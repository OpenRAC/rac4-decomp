#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Type1)(s32, s32);

extern s32 net_msg_1_89_callback[];
extern s32 net_msg_1_89_context[];

/* Handler for message 0x89 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 40 bytes. */
s32 net_handle_msg_1_89(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    Type1 cb = (Type1)net_msg_1_89_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_89_context[0]);
    }
    return 40;
}
