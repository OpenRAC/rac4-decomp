#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_5b_context_short_view[];
#define D_1BC964 (D_1BC964_[0])
extern s32 net_msg_1_5b_callback_short_view[];
#define D_1BCB5C (D_1BCB5C_[0])

/* Handler for message 0x5B of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 328 bytes. */
s32 net_handle_msg_1_5b(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_5b_callback != 0) {
        ((void (*)(s32, s32))net_msg_1_5b_callback)(message, net_msg_1_5b_context);
    }
    return 0x148;
}
