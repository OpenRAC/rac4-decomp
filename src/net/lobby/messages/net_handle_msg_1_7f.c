#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Type1)(s32, s32);
extern Type1 net_msg_1_7f_callback[];
extern s32 net_msg_1_7f_context[];

/* Handler for message 0x7F of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 240 bytes. */
s32 net_handle_msg_1_7f(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    Type1 fp = net_msg_1_7f_callback[0];

    if (fp != 0) {
        fp(message, net_msg_1_7f_context[0]);
    }
    return 0xF0;
}
