/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u8 pad0[4];
    s32 open;
    u8 pad8[0x44];
    s32 sent;
    s32 recv;
    u8 stats0[0x18];
    u8 stats1[0x18];
} Link_1EC38D0;

typedef struct {
    u8 pad0[4];
    s32 mode;
    s32 type;
    u8 padC[0x88];
    Link_1EC38D0 *links[2];
    void *dst;
} Conn_1EC38D0;

extern s32 net_session_lock();
extern void net_session_unlock(void);
extern Conn_1EC38D0 *net_session_find(s32);
extern s32 net_link_queue_message(void *, s32, s32, void *, u32, s32);
extern void dme_write_le16(u8 *, u16);
extern void *libc_memcpy(void *, void *, u32);
extern void dme_ring_used_bytes(void *, u32 *);
extern s32 rt_get_local_address(s32);

/* Sends up to 0x200 bytes on a connected session, to one peer or with 0xFFFE or 0xFFFF as
   special targets, optionally with the reliable message type. Uses the second link unless flags
   0x50 are set. Returns 0xCB2D when not connected. */
s32 net_session_send(s32 index, s32 target, s32 flags, void *data, u32 size, s32 reliable) {
    Conn_1EC38D0 *session;
    Link_1EC38D0 *second_link;
    void *link;
    s32 message_type;
    s32 result;
    s32 r = net_session_lock();

    if (r != 0) {
        return r;
    }
    if (data == 0 || size > 0x200) {
        result = 2;
    } else {
        result = 2;
        session = net_session_find(index);
        if (session != 0) {
            result = 0xCB2D;
            if (session->type == 8) {
                link = session->dst;
                second_link = session->links[1];
                if (session->mode == 1 && second_link != 0 && second_link->open != 0 && !(flags & 0x50)) {
                    link = second_link;
                }
                if (target == 0xFFFE) {
                    message_type = 2;
                } else if (target == 0xFFFF) {
                    message_type = 0xB;
                } else {
                    message_type = 3;
                }
                if (reliable != 0 && (u32)(message_type - 2) < 2) {
                    message_type += 0x30;
                }
                result = net_link_queue_message(link, message_type, target, data, size, flags);
            }
        }
    }
    net_session_unlock();
    return result;
}

/* Sends a payload to the set of peers given by a bit mask covering first index to last index,
   preceded by the mask's byte count and first index. The message goes out with the broadcast
   target 0xFFFF. */
s32 net_session_send_masked(s32 index, u32 first_index, u32 last_index, void *mask, s32 flags, void *payload, u32 payload_size, s32 reliable) {
    u8 buf[0x290];
    s32 message_type;
    void *link;
    Conn_1EC38D0 *session;
    Link_1EC38D0 *second_link;
    u8 *p;
    u32 mask_size;
    u32 total;
    u32 hdr;
    s32 result;
    s32 r = net_session_lock();

    if (r != 0) {
        return r;
    }
    if (mask == 0 || payload == 0 || payload_size > 0x200 || last_index < first_index) {
        result = 2;
    } else {
        mask_size = (u8)(((last_index - first_index) >> 3) + 1);
        result = 2;
        session = net_session_find(index);
        if (session != 0) {
            result = 0xCB2D;
            if (session->type == 8) {
                p = buf;
                link = session->dst;
                second_link = session->links[1];
                if (session->mode == 1 && second_link != 0 && second_link->open != 0 && !(flags & 0x50)) {
                    link = second_link;
                }
                message_type = 4;
                hdr = mask_size | 0x80;
                if (first_index == 0) {
                    hdr = mask_size;
                }
                *p++ = hdr;
                total = 1;
                if (first_index != 0) {
                    dme_write_le16(p, first_index);
                    p += 2;
                    total = 3;
                }
                libc_memcpy(p, mask, mask_size);
                p += mask_size;
                total += mask_size;
                libc_memcpy(p, payload, payload_size);
                total += payload_size;
                if (reliable != 0) {
                    message_type = 0x34;
                }
                result = net_link_queue_message(link, message_type, 0xFFFF, buf, total, flags);
            }
        }
    }
    net_session_unlock();
    return result;
}

/* Reports the bytes waiting in the send and receive queues of both links, and each as a
   percentage of capacity (capped at 100). Returns 0xCB20 when a capacity is zero. */
s32 net_session_get_queue_usage(s32 index, u32 *send_bytes, u32 *recv_bytes, u32 *send_percent, u32 *recv_percent) {
    u32 send_used;
    u32 recv_used;
    s32 ret = 0;
    s32 r = net_session_lock();
    u32 recv_total;
    Conn_1EC38D0 *session;
    Link_1EC38D0 *link;
    u32 i;
    u32 send_capacity;
    u32 send_total;
    u32 recv_capacity;
    u32 pct;

    if (r != 0) {
        return r;
    }
    session = net_session_find(index);
    send_capacity = 0;
    send_total = 0;
    recv_total = 0;
    recv_capacity = 0;
    if (session == 0) {
        ret = 2;
    } else {
        for (i = 0; i < 2; i++) {
            link = session->links[i];
            if (link != 0) {
                send_used = 0;
                recv_used = 0;
                dme_ring_used_bytes(link->stats1, &send_used);
                send_total += send_used;
                send_capacity += link->sent;
                dme_ring_used_bytes(link->stats0, &recv_used);
                recv_capacity += link->recv;
                recv_total += recv_used;
            }
        }
        *send_bytes = send_total;
        *recv_bytes = recv_total;
        if (send_capacity != 0) {
            pct = send_total * 100 / send_capacity;
            *send_percent = pct;
            if (pct > 100) {
                *send_percent = 100;
            }
        } else {
            *send_percent = 0;
            ret = 0xCB20;
        }
        if (recv_capacity != 0) {
            pct = recv_total * 100 / recv_capacity;
            *recv_percent = pct;
            if (pct > 100) {
                *recv_percent = 100;
            }
        } else {
            *recv_percent = 0;
            ret = 0xCB20;
        }
    }
    net_session_unlock();
    return ret;
}

/* Under the lock, calls `rt_get_local_address` with the argument, which fills in the local address. */
s32 net_session_get_local_address(s32 address_out) {
    s32 ret;

    s32 result;

    ret = net_session_lock();
    if (ret != 0) {
        return ret;
    }
    result = rt_get_local_address(address_out);
    net_session_unlock();
    return result;
}
