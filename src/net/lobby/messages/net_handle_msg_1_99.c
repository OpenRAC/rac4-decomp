#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_99_callback[];
extern s32 net_msg_1_99_context[];

/* Handler for message 0x99 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 92 bytes. */
s32 net_handle_msg_1_99(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*fp)(s32, s32) = (void (*)(s32, s32))net_msg_1_99_callback[0];

    if (fp != NULL) {
        fp(message, net_msg_1_99_context[0]);
    }
    return 92;
}
