#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_a6_callback[];
extern s32 net_msg_1_a6_context[];

/* Handler for message 0xA6 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 200 bytes. */
s32 net_handle_msg_1_a6(s32 a0, s32 a1, s32 a2, s32 message) {
    s32 fp = net_msg_1_a6_callback[0];

    if (fp != 0) {
        ((void (*)(s32, s32))fp)(message, net_msg_1_a6_context[0]);
    }
    return 200;
}
