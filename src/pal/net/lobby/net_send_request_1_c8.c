/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x14];
    u8 done;
    u8 pad15[3];
    s32 flags;
} Request;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    s32 fE4;
} Args;

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_lobby_received_field_flags;
extern s32 net_msg_1_c8_reply_awaited;
typedef void (*Callback)(void);
extern void *D_001BC8B8[];
extern Callback D_001BCAB0[];
extern s32 net_lobby_awaited_field_flags;
extern s32 net_send_message(s32, s32, s32, void *);

/* Starts request 0xC8 with two words and a mode; the mode's flag bits are turned into the library's own. */
s32 net_send_request_1_c8(Request *req, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    req->done = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    if (req->flags & 1) {
        net_lobby_awaited_field_flags = 0x78;
        if (req->flags & 2) {
            net_lobby_awaited_field_flags = 0x7A;
        }
        if (req->flags & 0x200) {
            net_lobby_awaited_field_flags |= 0x200;
        }
        req->flags = net_lobby_awaited_field_flags;
    } else {
        net_lobby_awaited_field_flags = req->flags;
    }
    net_lobby_received_field_flags = 0;
    net_msg_1_c8_reply_awaited = 1;
    D_001BCAB0[56] = (Callback)arg1;
    D_001BC8B8[56] = (void *)arg4;
    D_001BC8B8[57] = (void *)arg4;
    D_001BCAB0[57] = (Callback)arg2;
    return net_send_message(1, 0xC8, 0x24, req) == 0 ? 0 : -5;
}
