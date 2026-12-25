/* cflags: @ee32-040921 @eeas -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
} NetAddressWords;

typedef struct {
    s32 type;
    u8 pad4[0xC];
    NetAddressWords peer;
    s32 session;
    s32 socket;
    u8 pad20[8];
    u8 timer[0x2C];
    u8 queue[1];
} Link_1EC7140;

extern s32 dme_ring_repack(void *, s32, s32);
extern s32 dme_ring_write_span(void *, u32 *);
extern s32 dme_ring_write_pointer(void *, s32 *);
extern s32 rt_socket_receive(s32, s32, s32, s32 *);
extern s32 rt_socket_receive_from(s32, NetAddressWords *, s32 *, s32, s32, u32 *);
extern s32 net_clock_get(void *);
extern s32 func_01EA6E18(void *, u32);
extern s32 func_01EA8BD0(NetAddressWords, NetAddressWords);

/* Drains what the connection's socket has received into its queue, piece by piece: a stream connection reads plain data, a datagram connection keeps only packets from its peer and session. */
s32 func_01EC7140(Link_1EC7140 *link) {
    NetAddressWords from;
    u32 space;
    s32 data;
    u32 got;
    s32 session;
    void *queue = link->queue;
    s32 result;
    s32 more;
    u32 size;

    data = 0;
    space = 0;
    got = 0;
    result = dme_ring_repack(queue, 0, 0);
    if (result != 0) {
        return result;
    }
    dme_ring_write_span(queue, &space);
    if (space != 0) {
        do {
            got = 0;
            more = 0;
            result = dme_ring_write_pointer(queue, &data);
            if (result != 0) {
                return result;
            }
            if (link->type == 0) {
                size = 0x1000;
                if (space <= 0x1000) {
                    size = space;
                }
                result = rt_socket_receive(link->socket, data, size, (s32 *)&got);
                if (result != 0) {
                    return result;
                }
                if (got == size) {
                    more = 1;
                }
            } else if (link->type == 1) {
                if (space >= 0x248) {
                    result = rt_socket_receive_from(link->socket, &from, &session, data, 0x248, &got);
                    if (result != 0) {
                        return result;
                    }
                    if (got == 0) {
                        goto check;
                    }
                    if (session != link->session || func_01EA8BD0(from, link->peer) == 0) {
                        got = 0;
                    }
                    more = 1;
                }
            } else {
                return 4;
            }
            if (got != 0) {
                net_clock_get(link->timer);
                result = func_01EA6E18(queue, got);
                if (result != 0) {
                    return result;
                }
            }
        check:
            dme_ring_write_span(queue, &space);
        } while (space != 0 && more != 0);
    }
    return 0;
}
