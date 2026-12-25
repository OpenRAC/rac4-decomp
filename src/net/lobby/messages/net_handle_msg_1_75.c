#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the optional net hook with the 4th argument and a status value, then returns 28 */
extern s32 (*net_msg_1_75_callback[])(s32, s32);
extern s32 net_msg_1_75_context[];

/* Handler for message 0x75 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_75(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_75_callback[0] != 0) {
        net_msg_1_75_callback[0](message, net_msg_1_75_context[0]);
    }
    return 28;
}
