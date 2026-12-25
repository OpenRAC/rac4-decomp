#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* `net_handle_msg_1_cd`: calls the registered net callback (if any) with the 4th argument and a global value, then returns 32. */

extern s32 net_msg_1_cd_callback[];
extern s32 net_msg_1_cd_context[];

/* Handler for message 0xCD of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 32 bytes. */
s32 net_handle_msg_1_cd(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 (*cb)(s32, s32) = (s32 (*)(s32, s32))net_msg_1_cd_callback[0];
    if (cb != 0) {
        cb(message, net_msg_1_cd_context[0]);
    }
    return 0x20;
}
