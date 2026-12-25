#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_6d_context[];
extern s32 net_msg_1_6d_callback[];

/* Handler for message 0x6D of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 236 bytes. */
s32 net_handle_msg_1_6d(s32 a0, s32 a1, s32 a2, s32 message) {
    if (net_msg_1_6d_callback[0] != 0) {
        ((void (*)(s32, s32))net_msg_1_6d_callback[0])(message, net_msg_1_6d_context[0]);
    }

    return 0xEC;
}
