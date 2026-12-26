/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    char _p0[0x200];
    s32 (*message_handler)(u16, u8 *, s32, s32, s32);
    char _p204[0x14];
    s32 handler_context;
} Conn;

extern s32 net_session_on_peer_added(Conn *c, u16 src, u8 *pkt);
extern s32 net_session_on_greeting(void *c, u16 idx);
extern s32 net_session_on_peer_ready_reply(void *c, u16 idx);
extern s32 net_session_on_peer_value(void *c, u16 idx, void *pkt);
extern s32 net_session_on_peer_removed(u8 *c, s32 unused, void *pkt);
extern s32 net_session_on_lost_peer_report(u8 *c, s32 src, void *pkt);
extern s32 net_session_on_keepalive(u8 *c, s32 src);
extern s32 net_group_on_mode(u8 *c, s32 unused, void *pkt);
extern s32 net_group_on_member_joined(void *c, s32 src, void *pkt);
extern s32 net_group_on_member_reply(void *c, u16 src, void *pkt);
extern s32 net_group_on_member_left(u8 *c, s32 src, void *pkt);
extern int net_group_on_member_value(void *c, int unused, void *pkt);
extern s32 net_group_on_data(void *c, u16 src, u8 *pkt, s32 size);
extern s32 net_session_dispatch_game_message(void *c, u16 src, u8 *pkt, s32 size);
extern s32 net_session_on_clock_message(void *c, u16 src, u8 *pkt);
extern s32 net_session_on_join_data(s32 c, s32 src, void *pkt);
extern s32 net_session_on_peer_query(u8 *c, u16 src, u8 *pkt);

/* Dispatches a received message to the handler for its type. */
s32 net_session_dispatch_message(Conn *c, u16 src, s32 type, u8 *pkt, s32 size, s32 arg5)
{
    s32 res;

    switch (type) {
    case 0:
        res = net_session_on_peer_added(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 1:
        res = net_session_on_greeting(c, src);
        if (res != 0) {
            return res;
        }
        break;
    case 16:
        res = net_session_on_peer_ready_reply(c, src);
        if (res != 0) {
            return res;
        }
        break;
    case 2:
        res = net_session_on_peer_value(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 3:
        res = net_session_on_peer_removed((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 13:
        res = net_session_on_lost_peer_report((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 4:
        res = net_session_on_keepalive((u8 *)c, src);
        if (res != 0) {
            return res;
        }
        break;
    case 5:
        res = net_group_on_mode((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 6:
        res = net_group_on_member_joined(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 7:
        res = net_group_on_member_reply(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 8:
        res = net_group_on_member_left((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 9:
        res = net_group_on_member_value(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 10:
        c->message_handler(src, pkt + 2, size - 2, arg5, c->handler_context);
        return 0;
    case 11:
        res = net_group_on_data(c, src, pkt, size);
        if (res != 0) {
            return res;
        }
        break;
    case 14:
        res = net_session_dispatch_game_message(c, src, pkt, size);
        if (res != 0) {
            return res;
        }
        break;
    case 15:
        res = net_session_on_clock_message(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 17:
        res = net_session_on_join_data((s32)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 18:
        res = net_session_on_peer_query((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    }
    return 0;
}
