#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the global network callback with the 4th argument plus a global value, then returns 72 */
extern s32 net_msg_1_d3_callback[];
extern s32 net_msg_1_d3_context[];

/* Handler for message 0xD3 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 72 bytes. */
s32 net_handle_msg_1_d3(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_d3_callback[0] != 0) {
        ((void (*)(s32, s32))net_msg_1_d3_callback[0])(message, net_msg_1_d3_context[0]);
    }
    return 72;
}
