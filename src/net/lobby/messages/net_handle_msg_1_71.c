#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_71_callback[])(s32, s32);
extern s32 net_msg_1_71_context[];

/* Handler for message 0x71 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Calls the registered callback (if any) with the 4th argument and the fixed word, then returns 0x1C. */
s32 net_handle_msg_1_71(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    void (*fp)(s32, s32) = net_msg_1_71_callback[0];

    if (fp != 0) {
        fp(message, net_msg_1_71_context[0]);
    }
    return 0x1C;
}
