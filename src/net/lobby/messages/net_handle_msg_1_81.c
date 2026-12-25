#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Type1)(s32, s32);

extern Type1 net_msg_1_81_callback[];
extern s32 net_msg_1_81_context[];

/* Handler for message 0x81 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_81(s32 p0, s32 p1, s32 p2, s32 message) {
    if (net_msg_1_81_callback[0] != 0) {
        net_msg_1_81_callback[0](message, net_msg_1_81_context[0]);
    }
    return 0x1C;
}
