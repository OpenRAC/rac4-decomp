/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Hook)(void *, void *);
typedef struct {
    u8 pad0[0xE0];
    Hook fE0;
    Hook fE4;
} Packet;
typedef struct {
    u8 pad0[0xE0];
    void *fE0;
    void *fE4;
} MessageUserDataTable;

typedef struct {
    u8 pad0[0x14];
    u8 done;
    u8 pad15[3];
    s32 flags;
} Request;

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s32 net_lobby_received_field_flags;
extern s32 net_msg_1_c8_reply_awaited;
extern s32 net_lobby_awaited_field_flags[];
extern MessageUserDataTable D_001BC838;
extern Packet D_001BCA30;
extern s32 net_send_message(s32, s32, s32, s32);

/* Starts request 200 with two pairs of values and keeps the mode the request's flags ask for. Returns 0, or -15, -16 or -5. */
s32 net_send_request_1_c8(Request *request, Hook a, Hook b, s32 c, void *d) {
    s32 flags;

    request->done = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (net_lobby_connection == 0) {
        return -16;
    }
    flags = request->flags;
    if (flags & 1) {
        net_lobby_awaited_field_flags[0] = 0x78;
        if (flags & 2) {
            net_lobby_awaited_field_flags[0] = 0x7A;
        }
        if (flags & 0x200) {
            net_lobby_awaited_field_flags[0] |= 0x200;
        }
        request->flags = net_lobby_awaited_field_flags[0];
    } else {
        net_lobby_awaited_field_flags[0] = flags;
    }
    net_lobby_received_field_flags = 0;
    net_msg_1_c8_reply_awaited = 1;
    D_001BCA30.fE0 = a;
    D_001BC838.fE0 = d;
    D_001BC838.fE4 = d;
    D_001BCA30.fE4 = b;
    return net_send_message(1, 200, 0x24, (s32)request) == 0 ? 0 : -5;
}
