/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x11C];
    s8 is_last;
};

extern s32 net_lobby_received_field_flags;
extern s32 net_msg_1_c9_context;
extern s32 (*net_msg_1_c9_callback)(void *, s32);

/* Handler for message 0xC9 of class 1: sets bit 2 of the status flags when the end flag is 1,
   then passes the message to the application's callback. Returns the message size, 0x120 bytes. */
s32 net_handle_msg_1_c9(s32 arg0, s32 arg1, s32 arg2, Type1 *message) {
    if (message->is_last == 1) {
        net_lobby_received_field_flags |= 2;
    }
    if (net_msg_1_c9_callback != NULL) {
        net_msg_1_c9_callback(message, net_msg_1_c9_context);
    }
    return 0x120;
}
