#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_4_0e_callback[])(s32, s32);
extern s32 net_msg_4_0e_context[];

/* Handler for message 0x0E of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 432 bytes. */
s32 net_handle_msg_4_0e(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*fp)(s32, s32) = net_msg_4_0e_callback[0];

    if (fp != 0) {
        fp(message, net_msg_4_0e_context[0]);
    }
    return 0x1B0;
}
