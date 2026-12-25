#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_7b_callback[];
extern s32 net_msg_1_7b_context[];

/* Handler for message 0x7B of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 276 bytes. */
s32 net_handle_msg_1_7b(s32 p0, s32 p1, s32 p2, s32 message) {
    void (*callback)(s32, s32);

    callback = (void (*)(s32, s32))net_msg_1_7b_callback[0];
    if (callback != 0) {
        callback(message, net_msg_1_7b_context[0]);
    }
    return 0x114;
}
