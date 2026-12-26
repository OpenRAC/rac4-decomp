/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 id;
    s32 mode;
    s32 type;
    u8 padC[0x34];
    u8 caps0;
    u8 caps1;
    u8 pad42[0x22];
    s32 port;
    u32 key;
    u8 hasPort;
    u8 caps;
    u8 pad6E[0xA];
    s32 remotePort;
    u8 pad7C[4];
    u8 addr[8];
    s32 port2;
    u8 pad8C[0x10];
    void *dst;
    void *ctx;
    void (*onConnect)(void *, s32, s32, u32, s32);
} Peer_1EC5A10;

typedef struct {
    u8 pad0[8];
    s32 id;
    s32 state;
    u8 pad10[0x2C];
    s32 pending;
} Session_1EC5A10;

typedef struct {
    u8 pad0[0x24];
    s32 (*recvRaw)(s32, s32, u8 *);
    u8 pad28[0x18];
    s32 (*recv)(s32, u32, u32, u8 *, s32);
    u8 pad44[0x14];
    void (*connected)(s32, s32);
} NetHooks_1EC5A10;

typedef s32 (*Handler_1EC5A10)(Peer_1EC5A10 *, s32, u8 *, u32);

extern s32 D_0016955C;
extern NetHooks_1EC5A10 *net_callbacks;

extern void dme_read_le32(u8 *, u32 *);
extern void dme_read_le16(u8 *, void *);
extern void net_sync_reset(void);
extern s32 net_link_queue_message(void *, s32, s32, void *, u32, s32);
extern void rt_address_parse(void *, u8 *);
extern s32 net_session_is_index_valid(s32);
extern s32 net_session_handle_memory_query(Session_1EC5A10 *, s32, u8 *, s32);
extern s32 net_link_echo_message(Session_1EC5A10 *, s32, u8 *, s32);
s32 net_session_handle_join_reply(Peer_1EC5A10 *, s32, u8 *, u32);
s32 net_session_handle_peer_verify(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_connect_complete(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_peer_joined(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_app_message(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_notice(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_key_message(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_redirect(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 func_01EC6728(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_memory_write(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_ping_reply(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_sync_update(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_info_query(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_notification(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_server_hello(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_peer_query(Peer_1EC5A10 *, s32, u8 *, u32);
extern s32 net_session_handle_peer_query_list(Peer_1EC5A10 *, s32, u8 *, u32);

/* Handles one received message: passes tagged payloads to the game's receive hook, then
   dispatches by message type. Returns 0 or an error code. */
s32 net_session_handle_message(Peer_1EC5A10 *session, Session_1EC5A10 *link, s32 message_type, u8 *data, s32 size) {
    s32 has_tag = (message_type >> 7) & 1;
    u32 tag;
    u32 port;
    s32 result;
    s32 r;
    Handler_1EC5A10 handler;

    message_type &= 0x7F;
    tag = 0;
    result = 0;
    if (session->id != link->id) {
        return 2;
    }
    if (has_tag && size != 0) {
        dme_read_le32(data, &tag);
        data += 4;
        if (link->state != 1) {
            return 0xCB30;
        }
        if (tag == 0) {
            return 0xCB31;
        }
        if (message_type == 3 || message_type == 0x33 || message_type == 0x1B) {
            port = 0;
            dme_read_le16(data, &port);
            port = 0xFFFF;
            if (D_0016955C == 0 && session->mode == 1 && (message_type == 3 || message_type == 0x33)) {
                r = 0;
            } else {
                r = net_callbacks->recv(session->id & 0x7FFFFFFF, port, tag, data + 2, size - 2);
            }
        } else {
            if (D_0016955C == 0 && session->mode == 1 &&
                (message_type == 2 || message_type == 4 || message_type == 0x32 || message_type == 0x34)) {
                r = 0;
            } else {
                r = net_callbacks->recv(session->id & 0x7FFFFFFF, 0xFFFF, tag, data, size);
            }
        }
        if (r != 0) {
            return 0xC544;
        }
    }
    handler = 0;
    switch (message_type) {
        case 26:
            handler = net_session_handle_connect_complete;
            break;
        case 5:
            link->pending--;
            break;
        case 6:
        case 7:
            handler = net_session_handle_join_reply;
            break;
        case 8:
        case 9:
            handler = net_session_handle_peer_joined;
            break;
        case 17:
            handler = net_session_handle_notice;
            break;
        case 20:
            net_callbacks->recvRaw(session->id & 0x7FFFFFFF, session->id, data);
            break;
        case 24:
            handler = net_session_handle_redirect;
            break;
        case 25:
            if (session->type == 6) {
                handler = net_session_handle_peer_verify;
            }
            break;
        case 19:
        case 27:
            handler = net_session_handle_key_message;
            break;
        case 28:
            handler = func_01EC6728;
            break;
        case 29:
            result = net_session_handle_memory_query(link, message_type, data, size);
            break;
        case 30:
            handler = net_session_handle_memory_write;
            break;
        case 31:
            result = net_link_echo_message(link, message_type, data, size);
            break;
        case 34:
            handler = net_session_handle_info_query;
            break;
        case 37:
            handler = net_session_handle_server_hello;
            break;
        case 38:
            handler = net_session_handle_sync_update;
            break;
        case 40:
            handler = net_session_handle_peer_query;
            break;
        case 42:
            handler = net_session_handle_peer_query_list;
            break;
        case 44:
            break;
        case 46:
            handler = net_session_handle_ping_reply;
            break;
        case 48:
            handler = net_session_handle_notification;
            break;
        default:
            result = 4;
            break;
        case 2:
        case 3:
        case 4:
        case 10:
        case 50:
        case 51:
        case 52:
            if (session->type == 8) {
                handler = net_session_handle_app_message;
            }
            break;
    }
    if (handler != 0) {
        result = handler(session, message_type, data, size);
    }
    return result;
}

/* Handles the answer to a join request. Type 7 accepts and records the assigned index, key and
   address; type 6 rejects with a reason code that is passed to the connect callback. */
s32 net_session_handle_join_reply(Peer_1EC5A10 *session, s32 type, u8 *data, u32 size) {
    u16 remote;
    u16 port;
    u8 options[2];
    u32 key;
    u32 offset;
    s32 reason;
    s32 result;
    s32 id;

    reason = 0;
    if (type == 7) {
        offset = 0;
        if (!(offset + 1 < size)) {
            return 0xCB20;
        }
        dme_read_le16(data, &port);
        data += 2;
        options[0] = session->caps0;
        options[1] = session->caps1;
        session->hasPort = session->caps0;
        session->port = port;
        session->caps = session->caps1;
        if (session->caps1 & 4) {
            net_sync_reset();
        }
        result = net_link_queue_message(session->dst, 0x21, 0xFFFF, options, 2, 0xC0);
        if (result != 0) {
            return result;
        }
        offset += 2;
        if (!(offset + 1 < size)) {
            return 0xCB20;
        }
        dme_read_le32(data, &key);
        data += 4;
        session->key = key;
        offset += 4;
    } else if (type == 6) {
        if (size == 0) {
            return 0xCB20;
        }
        offset = 1;
        switch (*data++) {
            case 0:
                reason = 2;
                break;
            case 1:
                reason = 4;
                break;
            case 2:
                reason = 5;
                break;
            case 3:
                reason = 6;
                break;
            case 4:
                reason = 7;
                break;
            case 5:
                reason = 8;
                break;
            case 6:
                reason = 9;
                break;
            default:
                return 0xCB20;
        }
    } else {
        return 0xCB20;
    }
    if (!(offset + 1 < size)) {
        return 0xCB20;
    }
    dme_read_le16(data, &remote);
    data += 2;
    offset += 2;
    if (size < offset + 0x10) {
        return 0xCB20;
    }
    rt_address_parse(session->addr, data);
    if (type == 7) {
        session->remotePort = remote;
        if (session->hasPort == 0) {
            session->port = 0;
            session->remotePort = 1;
        }
        if (net_callbacks != 0) {
            net_callbacks->connected(session->id & 0x7FFFFFFF, session->port);
        }
        if (session->mode == 0) {
            session->type = type;
        } else if (session->mode == 1) {
            session->type = 5;
        } else {
            return 4;
        }
        return 0;
    }
    session->type = 0xB;
    if (session->onConnect != 0) {
        id = session->id;
        session->onConnect(session->ctx, 0, 0, remote, reason);
        if (net_session_is_index_valid(id) == 0) {
            return 0xCB23;
        }
    }
    return 0xCB24;
}

/* In state 6, checks the index and key in the message, records the new address and port, replies
   with type 0x17 and moves to state 7. */
s32 net_session_handle_peer_verify(Peer_1EC5A10 *session, s32 type, u8 *data, u32 size) {
    u32 value;
    u32 key;
    u32 offset;
    s32 result;

    if (session->type != 6) {
        return 0xCB20;
    }
    if (session->mode != 1) {
        return 0xCB20;
    }
    if (size == 0) {
        return 0xCB20;
    }
    offset = 0;
    if (!(offset + 1 < size)) {
        return 0xCB20;
    }
    dme_read_le16(data, &value);
    data += 2;
    offset += 2;
    if ((u16)value != session->port) {
        return 0xCB20;
    }
    if (!(offset + 1 < size)) {
        return 0xCB20;
    }
    dme_read_le32(data, &key);
    data += 4;
    offset += 4;
    if (key != session->key) {
        return 0xCB20;
    }
    if (!(offset + 1 < size)) {
        return 0xCB20;
    }
    dme_read_le16(data, &value);
    data += 2;
    offset += 2;
    if (size < offset + 0x10) {
        return 0xCB20;
    }
    rt_address_parse(session->addr, data);
    data += 0x10;
    offset += 0x10;
    if (!(offset + 1 < size)) {
        return 0xCB20;
    }
    dme_read_le16(data, &value);
    session->port2 = (u16)value;
    result = net_link_queue_message(session->dst, 0x17, 0xFFFF, 0, 0, 0xC0);
    if (result != 0) {
        return result;
    }
    session->type = 7;
    return 0;
}
