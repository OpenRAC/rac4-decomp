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
extern s8 D_00169CF8[];
extern s8 D_00169D10[];
extern s32 D_1BC8C4[];
extern s32 D_1BC8C8[];
extern s32 D_1BCABC[];
extern s32 D_1BCAC0[];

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
    if (libc_strcmp((char *)request, (char *)D_00169D10) == 0) {
        return -0x15;
    }
    libc_strcpy(D_00169CF8, request);
    D_1BCABC[0] = callback;
    D_1BC8C4[0] = user_data;
    goto tail;
slot_b:
    if (libc_strcmp((char *)request, (char *)D_00169CF8) == 0) {
        return -0x15;
    }
    libc_strcpy(D_00169D10, request);
    D_1BCAC0[0] = callback;
    D_1BC8C8[0] = user_data;
tail:
    return net_send_message(1, 0x47, 0x2C, (s32)request) == 0 ? 0 : -5;
}
