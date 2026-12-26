#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_ed_context_short_view[];
#define D_1BC930 (D_1BC930_[0])
extern s32 net_msg_1_ed_callback_short_view[];
#define D_1BCB28 (D_1BCB28_[0])

/* Handler for message 0xED of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 132 bytes. */
s32 net_handle_msg_1_ed(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*f)(s32, s32) = (void (*)(s32, s32))net_msg_1_ed_callback;

    if (f != 0) {
        f(message, net_msg_1_ed_context);
    }

    return 0x84;
}
