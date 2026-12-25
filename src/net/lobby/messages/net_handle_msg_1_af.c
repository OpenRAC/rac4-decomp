#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_msg_1_af_callback[])(s32, s32);
extern s32 net_msg_1_af_context[];

/* Handler for message 0xAF of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 508 bytes. */
/* Calls the registered net callback (if installed) with the 4th argument and the session pointer, then returns 508 */
s32 net_handle_msg_1_af(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_af_callback[0] != 0) {
        net_msg_1_af_callback[0](message, net_msg_1_af_context[0]);
    }
    return 508;
}
