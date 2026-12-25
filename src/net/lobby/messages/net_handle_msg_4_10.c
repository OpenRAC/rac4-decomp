#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_4_10_callback[];
extern s32 net_msg_4_10_context[];

/* Handler for message 0x10 of class 4: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 16 bytes. */
s32 net_handle_msg_4_10(s32 arg0, s32 arg1, s32 arg2, s32 message) {
    if (net_msg_4_10_callback[0] == 0) {
        goto done;
    }
    ((void (*)(s32, s32))net_msg_4_10_callback[0])(message, net_msg_4_10_context[0]);
done:
    return 0x10;
}
