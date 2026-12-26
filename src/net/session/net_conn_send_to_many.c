/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u16 f0; u16 f2; } BroadcastHeader;
typedef struct { void *data; s32 size; } Vec;
typedef struct { Vec v[8]; u32 total; s32 count; } Msg;
typedef struct { s32 state; u8 pad4[0x10]; s32 list[2]; u8 pad1C[0x48]; u16 sequence; u8 pad66[6]; s32 f6C; } NetConnection;
typedef struct { u8 pad0[4]; s32 mode; u8 pad8[0x50]; u8 *buffer; u8 pad5C[0x10]; u32 limit; } Obj;
typedef struct { u8 pad0[0x3C]; s32 (*sum)(s32, s32, void *, s32); } SumOps;

extern SumOps *net_callbacks;
extern void *libc_memcpy(void *, const void *, s32);
extern void net_packet_write_header(Obj *o, NetConnection *peer, u16 flags, s32 len, BroadcastHeader *h);
extern s32 net_queue_packet(void *, void *, Msg *, s32, s32);

/* Read the type bits of a header and the size that a header of this type has. */
static inline void read_type(BroadcastHeader *header, u16 *type, u16 *size)
{
    ((u8 *)type)[0] = ((u8 *)header)[0];
    ((u8 *)type)[1] = ((u8 *)header)[1];
    *type &= 0xF800;
    if (*type & 0x6000) {
        *size = 4;
    } else {
        *size = 2;
    }
}

/* Send a message to every connected peer, behind a header of its own. */
s32 net_conn_send_to_many(Obj *o, NetConnection **peers, s32 count, u16 flags, Msg *msg)
{
    Msg out;
    BroadcastHeader header;
    u16 type, size;
    s32 sum;
    s32 i, used, r;

    sum = 0;
    if (!o) {
        return 0xD2F2;
    }
    if (!peers) {
        return 2;
    }
    if (!count || !msg || msg->total == 0 || o->limit < msg->total) {
        return 2;
    }
    if (o->mode != 1) {
        flags &= 0x7FFF;
    }
    if (flags & 0x8000) {
        used = 0;
        for (i = msg->count - 1; i >= 0; i--) {
            libc_memcpy(o->buffer + used, msg->v[i].data, msg->v[i].size);
            used += msg->v[i].size;
        }
        sum = net_callbacks->sum(-1, 0xFFFE, o->buffer, msg->total);
        out.count = 0;
        out.total = 0;
        if (out.count < 8) {
            out.v[out.count].data = o->buffer;
            out.v[out.count].size = msg->total;
            out.total += msg->total;
            out.count++;
        }
    } else {
        out = *msg;
    }
    for (i = 0; i < count; i++) {
        if (peers[i] && peers[i]->state == 0xD) {
            net_packet_write_header(o, peers[i], flags, out.total, &header);
            read_type(&header, &type, &size);
            if (out.count < 8) {
                out.v[out.count].data = &header;
                out.v[out.count].size = size;
                out.total += size;
                out.count++;
            }
            r = net_queue_packet(o, peers[i]->list, &out, 0x8000, sum);
            out.count--;
            out.total -= out.v[out.count].size;
            if (r != 0 && (flags & 0x4000)) {
                peers[i]->sequence--;
                return r;
            }
            if (flags & 0x1000) {
                peers[i]->f6C++;
            }
        }
    }
    return 0;
}
