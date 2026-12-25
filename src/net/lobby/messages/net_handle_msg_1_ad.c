#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_ad_context[];
extern void (*net_msg_1_ad_callback[])(s32, s32);

/* Handler for message 0xAD of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 508 bytes. */
s32 net_handle_msg_1_ad(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_1_ad_callback[0] != 0) {
        net_msg_1_ad_callback[0](message, net_msg_1_ad_context[0]);
    }
    return 508;
}
