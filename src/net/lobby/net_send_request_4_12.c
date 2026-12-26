/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*LobbyCallback)(void *, void *);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} PendingSessionWords;

extern s32 net_lobby_state;
extern s32 net_lobby_connection;
extern s16 D_00169CD8;
extern s32 net_request_4_12_user_data[2];
extern s32 net_request_4_12_callback[2];
extern PendingSessionWords net_request_4_12_resend_record;
extern s32 net_send_message(s32, s32, s32, void *);

/* Stores the callback and its context, copies the request's six words into the packet and submits it. */
s32 net_send_request_4_12(u8 *request, LobbyCallback callback, void *context) {
    s32 first;
    s32 second;

    request[0x14] = 0;
    if (net_lobby_state != 1) {
        return -15;
    }
    if (!net_lobby_connection) {
        return -16;
    }
    D_00169CD8 = 0;
    *(LobbyCallback *)net_request_4_12_callback = callback;
    first = *(s32 *)(request + 0x2C);
    second = *(s32 *)(request + 0x28);
    net_request_4_12_resend_record.f10 = first;
    net_request_4_12_resend_record.f14 = second;
    *(void **)net_request_4_12_user_data = context;
    net_request_4_12_resend_record.f0 = *(s32 *)(request + 0x18);
    net_request_4_12_resend_record.f4 = *(s32 *)(request + 0x1C);
    net_request_4_12_resend_record.f8 = *(s32 *)(request + 0x20);
    net_request_4_12_resend_record.fC = *(s32 *)(request + 0x24);
    return net_send_message(4, 0x12, 0x30, request) ? -5 : 0;
}
