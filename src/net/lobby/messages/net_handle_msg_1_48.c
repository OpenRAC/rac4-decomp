/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x11C];
    s8 is_last;
};

s32 libc_strncmp(void *, s8 *, s32);
extern s8 net_msg_1_47_pending_id[];
extern s8 net_msg_1_47_second_pending_id[];
extern s32 net_reply_1_47_first_user_data[];
extern s32 net_reply_1_47_second_user_data[];
extern s32 (*net_reply_1_47_first_callback)(void *, s32);
extern s32 (*net_reply_1_47_second_callback)(void *, s32);

/* Handler for message 0x48 of class 1: compares its 21-byte id with two stored request ids,
   clears the matching one when the end flag is set and calls that request's callback. Returns
   the message size, 0x120 bytes. */
s32 net_handle_msg_1_48(s32 arg0, s32 arg1, s32 arg2, Type1 *message) {
    if (libc_strncmp(message, net_msg_1_47_pending_id, 0x15) == 0) {
        if (message->is_last != 0) {
            net_msg_1_47_pending_id[0] = 0;
        }
        if (net_reply_1_47_first_callback != NULL) {
            net_reply_1_47_first_callback(message, net_reply_1_47_first_user_data[0]);
        }
    } else if (libc_strncmp(message, net_msg_1_47_second_pending_id, 0x15) == 0) {
        if (message->is_last != 0) {
            net_msg_1_47_second_pending_id[0] = 0;
        }
        if (net_reply_1_47_second_callback != NULL) {
            net_reply_1_47_second_callback(message, net_reply_1_47_second_user_data[0]);
        }
    }
    return 0x120;
}
