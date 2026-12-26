#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_4_38_context_short_view[];
#define D_1BC92C (D_1BC92C_[0])
extern s32 net_msg_4_38_callback_short_view[];
#define D_1BCB24 (D_1BCB24_[0])

/* Handler for message 0x38 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 420 bytes. */
/* Calls the registered callback (if any) with the 4th argument and a global value, then returns 420. */
s32 net_handle_msg_4_38(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*f)(s32, s32) = (void (*)(s32, s32))net_msg_4_38_callback;

    if (f != 0) {
        f(message, net_msg_4_38_context);
    }

    return 0x1A4;
}
