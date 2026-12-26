/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 libc_strcpy(void *, void *);
extern s32 net_send_message(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s8 net_msg_1_47_pending_id[];
extern s8 net_msg_1_47_second_pending_id[];
extern s32 net_reply_1_47_first_user_data_short[];
extern s32 net_reply_1_47_second_user_data_short[];
extern s32 net_reply_1_47_first_callback_short[];
extern s32 net_reply_1_47_second_callback_short[];

/* Sets the flags of the object at request, stores callback and user_data in the slot its link selects, then runs `net_send_message`. */
s32 net_send_request_1_47(s8 *request, s32 callback, s32 user_data)
{
    s32 cur;
    s32 slot;

    request[0x14] = 0;
    request[0x25] = 0;
    cur = net_lobby_state;
    if (cur != 1) {
        return -0xF;
    }
    if (net_lobby_connection == 0) {
        return -0x10;
    }
    if (request[0] == 0) {
        return -0x15;
    }
    slot = *(s32 *)(request + 0x28);
    if (slot == 0) {
        goto slot_a;
    }
    if (slot == cur) {
        goto slot_b;
    }
    return -0x15;
slot_a:
    if (libc_strcmp((char *)request, (char *)net_msg_1_47_second_pending_id) == 0) {
        return -0x15;
    }
    libc_strcpy(net_msg_1_47_pending_id, request);
    net_reply_1_47_first_callback_short[0] = callback;
    net_reply_1_47_first_user_data_short[0] = user_data;
    goto tail;
slot_b:
    if (libc_strcmp((char *)request, (char *)net_msg_1_47_pending_id) == 0) {
        return -0x15;
    }
    libc_strcpy(net_msg_1_47_second_pending_id, request);
    net_reply_1_47_second_callback_short[0] = callback;
    net_reply_1_47_second_user_data_short[0] = user_data;
tail:
    return net_send_message(1, 0x47, 0x2C, (s32)request) == 0 ? 0 : -5;
}
