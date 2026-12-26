/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* The state of a connection. */
typedef enum { STATE_0, STATE_6 = 6, STATE_8 = 8 } State1;

typedef struct {
    u8 pad0[8];
    State1 f8;
    u8 padC[0x6D - 0xC];
    u8 f6D;
    u8 pad6E[0x8C - 0x6E];
    s32 f8C[2];
} Type1;

typedef struct {
    s32 f0;
    u8 pad4[0x20 - 4];
    s32 flush_clock[4];
    u32 ping_interval_ms;
    s32 ping_clock[2];
    s32 ping_count;
    u32 flush_delay_ms;
    s32 f44;
    s32 f48;
    u8 pad4C[0x6C - 0x4C];
    s32 send_ring[4];
} LinkChannel;

extern s32 dme_ring_repack(s32 *, s32, s32);
extern s32 dme_ring_used_bytes(s32 *, s32 *);
extern s32 dme_write_le16(u8 *, s32);
extern s32 net_clock_get(s32 *);
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern s32 net_sync_due(s32 *);
extern s32 net_session_send_peer_address(Type1 *, LinkChannel *);
extern s32 net_link_queue_message(LinkChannel *, s32, s32, u8 *, u32, s32);
extern s32 net_link_flush_send(LinkChannel *);
extern s32 net_link_write_packet(LinkChannel *);
extern s32 net_session_send_ping(Type1 *, LinkChannel *);

/* Does the timed work of one channel of a connection: the greeting, the keep-alive message, the reply that
 * is due and the flush of the packets that still wait. Returns 0 or the first error. */
s32 net_session_update_link(Type1 *connection, LinkChannel *channel) {
    u8 ping;
    u8 id[16];
    s32 now;
    u32 elapsed;
    s32 waiting;
    s32 flushed = 0;
    s32 blocked = 0;
    s32 result;
    s32 type;
    u8 *data;
    u32 length;

    ping = 0xA5;
    waiting = 0;
    elapsed = 0;
    if (connection->f8 == STATE_8) {
        if ((connection->f6D & 4) && channel->f0 == 0) {
            now = 0;
            net_sync_due(&now);
            if (now != 0) {
                net_session_send_ping(connection, channel);
            }
        }
        if (channel->ping_interval_ms != 0) {
            net_clock_elapsed_ms(channel->ping_clock, &elapsed);
            if (elapsed > channel->ping_interval_ms) {
                result = net_link_queue_message(channel, 5, 0xFFFF, &ping, 1, 0x40);
                if (result != 0) {
                    return result;
                }
                net_clock_get(channel->ping_clock);
                channel->ping_count++;
            }
        }
    } else if (connection->f8 == STATE_6 && channel->f0 == 1) {
        net_clock_elapsed_ms(connection->f8C, &elapsed);
        if (elapsed > 200) {
            result = net_session_send_peer_address(connection, channel);
            if (result != 0) {
                return result;
            }
        }
    }
    if (channel->f44 != 0 && channel->f48 != 0xFFFF) {
        if (channel->f48 == 0xFFFE) {
            type = 15;
            data = NULL;
            length = 0;
        } else {
            type = 16;
            dme_write_le16(id, (u16)channel->f48);
            data = id;
            length = 2;
        }
        result = net_link_queue_message(channel, type, 0xFFFF, data, length, 0x40);
        if (result != 0) {
            return result;
        }
    }
    net_clock_elapsed_ms(channel->flush_clock, &elapsed);
    if (elapsed > channel->flush_delay_ms || channel->flush_delay_ms == 0 || channel->f44 != 0 || connection->f8 != STATE_8) {
        flushed = 1;
        if (net_link_write_packet(channel) == 0xCB2C) {
            blocked = 1;
        } else {
            channel->f44 = 0;
        }
    }
    dme_ring_used_bytes(channel->send_ring, &waiting);
    if (waiting != 0) {
        if (flushed) {
            result = net_link_flush_send(channel);
            if (result != 0) {
                return result;
            }
            result = dme_ring_repack(channel->send_ring, 0, 0);
            if (result != 0) {
                return result;
            }
        }
        if (blocked) {
            if (net_link_write_packet(channel) != 0xCB2C) {
                channel->f44 = 0;
            }
        }
    }
    return 0;
}
