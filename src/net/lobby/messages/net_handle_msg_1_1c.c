#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_1c_context_short_view[];
#define D_1BC8E0 (D_1BC8E0_[0])
extern void *net_msg_1_1c_callback_short_view[];
#define D_1BCAD8 (D_1BCAD8_[0])

/* Handler for message 0x1C of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 48 bytes. */
/* Calls the registered callback, if any, with the 4th argument and a global value, then returns 0x30. */
s32 net_handle_msg_1_1c(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_1c_callback != NULL) {
        ((void (*)(s32, s32))net_msg_1_1c_callback)(message, net_msg_1_1c_context);
    }
    return 0x30;
}
