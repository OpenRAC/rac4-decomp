#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_4_1b_context_short_view[];
#define D_1BC950 (D_1BC950_[0])
extern void *net_msg_4_1b_callback_short_view[];
#define D_1BCB48 (D_1BCB48_[0])

/* Handler for message 0x1B of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Calls the registered callback, if any, with the 4th argument and a global value, then returns 0x1C. */
s32 net_handle_msg_4_1b(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_4_1b_callback != NULL) {
        ((void (*)(s32, s32))net_msg_4_1b_callback)(message, net_msg_4_1b_context);
    }
    return 0x1C;
}
