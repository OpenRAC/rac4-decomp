#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_14_context_short_view[];
#define D_1BC864 (D_1BC864_[0])
extern void *net_msg_1_14_callback_short_view[];
#define D_1BCA5C (D_1BCA5C_[0])

/* Handler for message 0x14 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Calls the registered callback, if any, with the 4th argument and a global value, then returns 0x1C. */
s32 net_handle_msg_1_14(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_14_callback != NULL) {
        ((void (*)(s32, s32))net_msg_1_14_callback)(message, net_msg_1_14_context);
    }
    return 0x1C;
}
