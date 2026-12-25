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
    s32 f20[4];
    u32 f30;
    s32 f34[2];
    s32 f3C;
    u32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[0x6C - 0x4C];
    s32 f6C[4];
} Type2;

extern s32 dme_ring_repack(s32 *, s32, s32);
extern s32 func_01EA71C8(s32 *, s32 *);
extern s32 dme_write_le16(u8 *, s32);
extern s32 net_clock_get(s32 *);
extern s32 net_clock_elapsed_ms(s32 *, u32 *);
extern s32 net_sync_due(s32 *);
extern s32 func_01EC54F8(Type1 *, Type2 *);
extern s32 func_01EC5618(Type2 *, s32, s32, u8 *, u32, s32);
extern s32 func_01EC7018(Type2 *);
extern s32 func_01EC7368(Type2 *);
extern s32 func_01EC7D38(Type1 *, Type2 *);

/* Does the timed work of one channel of a connection: the greeting, the keep-alive message, the reply that
 * is due and the flush of the packets that still wait. Returns 0 or the first error. */
s32 func_01EC4AB8(Type1 *connection, Type2 *channel) {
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
                func_01EC7D38(connection, channel);
            }
        }
        if (channel->f30 != 0) {
            net_clock_elapsed_ms(channel->f34, &elapsed);
            if (elapsed > channel->f30) {
                result = func_01EC5618(channel, 5, 0xFFFF, &ping, 1, 0x40);
                if (result != 0) {
                    return result;
                }
                net_clock_get(channel->f34);
                channel->f3C++;
            }
        }
    } else if (connection->f8 == STATE_6 && channel->f0 == 1) {
        net_clock_elapsed_ms(connection->f8C, &elapsed);
        if (elapsed > 200) {
            result = func_01EC54F8(connection, channel);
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
        result = func_01EC5618(channel, type, 0xFFFF, data, length, 0x40);
        if (result != 0) {
            return result;
        }
    }
    net_clock_elapsed_ms(channel->f20, &elapsed);
    if (elapsed > channel->f40 || channel->f40 == 0 || channel->f44 != 0 || connection->f8 != STATE_8) {
        flushed = 1;
        if (func_01EC7368(channel) == 0xCB2C) {
            blocked = 1;
        } else {
            channel->f44 = 0;
        }
    }
    func_01EA71C8(channel->f6C, &waiting);
    if (waiting != 0) {
        if (flushed) {
            result = func_01EC7018(channel);
            if (result != 0) {
                return result;
            }
            result = dme_ring_repack(channel->f6C, 0, 0);
            if (result != 0) {
                return result;
            }
        }
        if (blocked) {
            if (func_01EC7368(channel) != 0xCB2C) {
                channel->f44 = 0;
            }
        }
    }
    return 0;
}
