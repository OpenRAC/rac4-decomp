#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_4_3a_context_short_view[];
#define D_1BCA28 (D_1BCA28_[0])
extern s32 net_msg_4_3a_callback_short_view[];
#define D_1BCC20 (D_1BCC20_[0])

/* Handler for message 0x3A of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_4_3a(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*f)(s32, s32) = (void (*)(s32, s32))net_msg_4_3a_callback;

    if (f != 0) {
        f(message, net_msg_4_3a_context);
    }

    return 0x1C;
}
