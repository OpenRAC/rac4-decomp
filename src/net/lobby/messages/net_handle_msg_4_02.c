#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_4_02_callback[])(s32, s32);
extern s32 net_msg_4_02_context[];

/* Handler for message 0x02 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 24 bytes. */
// Calls the registered network callback (if any) with the third argument and returns 24.
s32 net_handle_msg_4_02(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*fp)(s32, s32) = net_msg_4_02_callback[0];
    if (fp != 0) {
        fp(message, net_msg_4_02_context[0]);
    }
    return 0x18;
}
