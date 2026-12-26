/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 pad, mode;
    u8 p8[0x70];
    u16 id;
} Obj;
typedef struct {
    int active;
    u8 gap[16];
    u16 flags;
} Entry;
typedef struct {
    s32 pad[5];
    s32 queue[3];
    Entry *head;
    u8 p24[0x38];
    u16 id;
    u8 p5e[6];
    u16 seq;
    u8 p66[14];
    int key;
} NetConnection;
typedef struct {
    u16 flags, seq;
} Hdr;
typedef struct {
    u32 code;
    u8 type, zero;
    u16 src, dst;
    u8 data[64];
} Msg;
typedef struct {
    u8 pad[48];
    void (*fill)(int, int, u8 *);
} Ops;
extern Ops *net_callbacks_pal;
extern void net_queue_free_all(s32 *);
extern void net_packet_write_header(Obj *, NetConnection *, u16, s32, Hdr *);
extern s32 net_queue_packet(Obj *, s32 *, PalNetSpans *, u16, int);
/* Queues a connection message from a peer to the transport's other side, with 64 extra bytes
   from a hook when the object's mode is 1. Does nothing while an earlier queued entry is still
   active, unless that entry is flagged 0x800, in which case it is dropped first. */
s32 func_01EC0DB8__pal(Obj *transport, NetConnection *peer) {
    Hdr hdr;
    PalNetSpans list;
    Msg msg;
    Hdr info;
    Entry *entry;
    int message_size, result;
    u16 flags;
    while ((entry = peer->queue ? peer->head : NULL) && entry->active) {
        if (entry->flags & 0x800)
            goto remove;
        return 0;
    }
    goto build;
remove:

    net_queue_free_all(peer->queue);
    peer->seq--;
build:
    msg.code = 0x20a0013;
    msg.type = 2;
    msg.src = peer->id;
    msg.dst = transport->id;
    msg.zero = 0;
    if (transport->mode == 1) {
        message_size = 74;
        net_callbacks_pal->fill(-1, peer->key, msg.data);
        flags = 0xc000;
    } else {
        message_size = 10;
        flags = 0x4000;
    }
    net_packet_write_header(transport, peer, flags, message_size, &hdr);
    ((u8 *)&info)[0] = ((u8 *)&hdr)[0];
    ((u8 *)&info)[1] = ((u8 *)&hdr)[1];
    info.flags &= 0xf800;
    if (info.flags & 0x6000)
        info.seq = 4;
    else
        info.seq = 2;
    list.total = list.count = 0;
    if (list.count < 8) {
        list.v[list.count].data = &msg;
        list.v[list.count].size = message_size;
        list.total += message_size;
        list.count++;
    }
    if (list.count < 8) {
        int n = info.seq;
        list.v[list.count].data = &hdr;
        list.v[list.count].size = n;
        list.total += n;
        list.count++;
    }
    result = net_queue_packet(transport, peer->queue, &list, 0x8800, 0);
    if (result)
        peer->seq--;
    return result;
}
