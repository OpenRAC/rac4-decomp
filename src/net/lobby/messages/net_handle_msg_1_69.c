#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_69_context[];
extern s32 net_msg_1_69_callback[];

/* Handler for message 0x69 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_69(s32 a0, s32 a1, s32 a2, s32 message) {
    if (net_msg_1_69_callback[0] != 0) {
        ((void (*)(s32, s32))net_msg_1_69_callback[0])(message, net_msg_1_69_context[0]);
    }

    return 28;
}
