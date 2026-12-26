#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_59_context_short_view[];
#define D_1BC960 (D_1BC960_[0])
extern s32 net_msg_1_59_callback_short_view[];
#define D_1BCB58 (D_1BCB58_[0])

/* Handler for message 0x59 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 360 bytes. */
s32 net_handle_msg_1_59(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_59_callback != 0) {
        ((void (*)(s32, s32))net_msg_1_59_callback)(message, net_msg_1_59_context);
    }
    return 0x168;
}
