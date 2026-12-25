#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_4_34_callback[];
extern s32 net_msg_4_34_context[];

/* Handler for message 0x34 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 32 bytes. */
s32 net_handle_msg_4_34(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    s32 temp_v1 = net_msg_4_34_callback[0];

    if (temp_v1 != 0) {
        ((void (*)(s32, s32))temp_v1)(message, net_msg_4_34_context[0]);
    }
    return 0x20;
}
