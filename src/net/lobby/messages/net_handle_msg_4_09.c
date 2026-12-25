#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_4_09_callback[4])(s32, s32);
extern s32 net_msg_4_09_context[4];

/* Handler for message 0x09 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 72 bytes. */
/* Calls the network callback in `net_msg_4_09_callback`[0] with the fourth argument and
   `net_msg_4_09_context`[0] when one is registered, then returns 0x48. */
s32 net_handle_msg_4_09(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_4_09_callback[0] != 0) {
        net_msg_4_09_callback[0](message, net_msg_4_09_context[0]);
    }
    return 0x48;
}
