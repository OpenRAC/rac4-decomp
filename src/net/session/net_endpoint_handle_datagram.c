/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct { u8 bytes[8]; } A8;

typedef struct { u8 pad[0x5C]; u8 *data; } Context;
typedef struct { u8 pad[0x34]; u8 state[0x2C]; s32 id; u8 pad64[0x10]; s32 key; } Peer;
typedef struct { u8 pad[0x40]; s32 (*verify)(s32, s32, u32, u8 *, u16); } Ops;

extern Ops *net_callbacks;
extern s32 func_01EA8BA0(A8);
extern Peer *func_01EC1AF0(Context *, u8 *, A8, void *);
extern s32 func_01EC14B8(Peer *, u8 *, u32, u16 *);
extern void net_clock_read(void *);
extern s32 func_01EC13E8(Peer *);
extern s32 func_01EC1310(Context *, u8 *, Peer *);
extern s32 func_01EC0FA8(Context *, Peer **, u8 *, A8, void *);
extern s32 func_01EC19D0(Context *, u8 *, A8, void *);
extern s32 func_01EC1438(Context *, u8 *, Peer *);
extern s32 func_01EC1670(Context *, u8 *, Peer *, s32);
extern s32 net_connection_on_handshake(Context *, Peer *, u8 *, u8 *, void *);

static inline void read16(u16 *dst, const u8 *p, u16 mask)
{
    ((u8 *)dst)[0] = p[0];
    ((u8 *)dst)[1] = p[1];
    *dst &= mask;
}

static inline void headerSize(u16 *bits, u16 *size) {
    if (*bits & 0x6000) *size = 4;
    else *size = 2;
}

static inline void getBlock(u8 *p, u16 *n, u8 **block, u8 **payload)
{
    *block = *payload = p + *n;
}

/* Handles one received datagram: finds its connection, processes the acknowledgments, then walks
   the messages in it, verifying checksums and handing handshake and data messages on. Returns
   0xD2F5 for a malformed one. */
s32 net_endpoint_handle_datagram(Context *endpoint, A8 address, void *port, u32 datagram_size) {
    u16 extra;
    u16 len;
    u16 flags;
    u16 h1;
    u16 hlen;
    u16 h2;
    u16 skip;
    Peer *connection;
    u32 checksum;
    s32 special, same;
    s32 status = 0;
    s32 process = 0;
    u8 *data;
    u8 *p;
    u8 *first;
    u8 *payload;
    u8 *block;
    u32 pos;
    s32 tagged;
    s32 err;

    connection = 0;
    special = 0;
    same = 0;
    if (func_01EA8BA0(address)) return 2;
    if (!port) return 2;
    data = endpoint->data;
    pos = 2;
    connection = func_01EC1AF0(endpoint, data, address, port);
    if (connection) {
        if (*(u16 *)data & 0x4000) {
            extra = 0;
            err = func_01EC14B8(connection, data + 2, datagram_size - 2, &extra);
            if (err) return err;
            pos += extra;
        }
        if ((*(u16 *)data & 0x3FF) == connection->id) same = 1;
        else net_clock_read(connection->state);
    }
    if (datagram_size == pos) return 0;
    if (datagram_size - pos < 2) return 0xD2F5;
    first = p = data + pos;
    read16(&len, p, 0x7FF);
    if (connection) {
        if (*(u16 *)data & 0x1000) {
            err = func_01EC13E8(connection);
            if (err) return err;
        }
        if (*(u16 *)data & 0x2000) {
            err = func_01EC1310(endpoint, p, connection);
            if (err) return err;
        }
    }
    if (*(u16 *)data & 0x8000) {
        if (!connection) {
            if (*(u16 *)data & 0x800) {
                err = func_01EC0FA8(endpoint, &connection, data, address, port);
                if (err) return err;
                if (connection) {
                    process = 1;
                    special = 1;
                }
            } else if ((*(u16 *)data & 0x3FF) == 0x1C3) {
                err = func_01EC19D0(endpoint, first, address, port);
                if (err) return err;
            }
        } else {
            u16 header;
            u16 raw;
            ((u8 *)&flags)[0] = first[0];
            ((u8 *)&flags)[1] = first[1];
            raw = flags;
            header = *(u16 *)data;
            flags = raw & 0xF800;
            if (header & 0x800) {
                process = 1;
                special = 1;
            } else if (!len) {
                err = func_01EC1438(endpoint, data, connection);
                if (err) return err;
            } else {
                process = 1;
            }
        }
    }
    if (!process) return 0;
    while (status == 0 && pos < datagram_size) {
        p = data + pos;
        read16(&h1, p, 0xF800);
        headerSize(&h1, &hlen);
        getBlock(p, &hlen, &block, &payload);
        read16(&len, p, 0x7FF);
        read16(&flags, p, 0xF800);
        read16(&h2, p, 0xF800);
        headerSize(&h2, &skip);
        pos += skip + len;
        if (flags & 0x8000) {
            pos += 4;
            __builtin_memcpy(&checksum, payload + len, 4);
            tagged = 1;
        } else {
            checksum = 0;
            tagged = 0;
        }
        if (pos > datagram_size) {
            status = 0xD2F5;
            break;
        }
        if (tagged) {
            if (special) {
                block = payload + 10;
                len -= 10;
            }
            if (net_callbacks->verify(-1, connection->key, checksum, block, len)) { status = 0xD2F5; break; }
        }
        if (!special) status = func_01EC1670(endpoint, p, connection, same);
        else status = net_connection_on_handshake(endpoint, connection, data, p, port);
    }
    return status;
}
