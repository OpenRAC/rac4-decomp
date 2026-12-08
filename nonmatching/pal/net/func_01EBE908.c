/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 916 / disc 920.
 *
 * Stopped after 8 stock PAL runs. Best faithful candidate p6.c is SIZE 916/920. A typed entry cursor closed much of the second loop. Distinct null returns, header/result grouping and optimization profiles did not close the remainder. The frame is 0xD0 instead of 0xC0, with the initial peer-array pointer spilled and the rollback state and iterator held differently. Additional deltas are the initial validation branches, paired span-field stores, and the final loop/update branch shape. Scratch p1.c was never compiled and is unsuitable because its initial rollback expression names the first peer rather than the current entry.
 *
 * PAL 01EB2CD0 installs 01EB3F68 in slot 0x3C of the table canonically named D_001681A0 (PAL 00168220). The indirect call consumes four arguments: -1, 0xFFFE, the assembled buffer pointer and its total length. 01EBFA50 consumes the transport, current peer, 16-bit flags, live message length and four-byte header destination, and updates the current peer sequence according to flags. 01EBFB30 reads the span count and lengths, temporarily appends its own header when room permits, and forwards a status from the block queue. The earlier providers also need consistent typed owners for the transport, peer, header and span arguments before landing. Both source and queued messages require live span pointers and consistent lengths; reserve room for the headers when constructing a complete frame. The flattened input must fit the transport buffer and the peer vector must have count live slots. No exact object or relocation proof was claimed.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EBE908 nonmatching/pal/net/func_01EBE908.c --diff
 */
#include "pal/net_peers.h"

typedef struct {
    u16 flags;
    u16 sequence;
} TransportHeader;

typedef struct {
    u8 pad00[4];
    s32 mode;
    u8 pad08[0x50];
    u8 *buffer;
    u8 pad5C[0x10];
    u32 capacity;
} Transport;

struct PalNetTransportPeer {
    s32 state;
    u8 pad04[0x10];
    u8 endpoint[0x50];
    u16 sequence;
    u8 pad66[6];
    u32 sent;
};

typedef struct {
    u8 pad00[0x3C];
    u32 (*submit)(s32, s32, u8 *, u32);
} TransportCallbacks;

extern TransportCallbacks *D_001681A0;
extern void *func_0011A370(void *, const void *, u32);
extern void func_01EBFA50(Transport *, PalNetTransportPeer *, u16, s32, TransportHeader *);
extern s32 func_01EBFB30(void *, void *, PalNetSpans *, u16, u32);

/* Queues a copy of the message for each active peer. */
s32 func_01EBE908(Transport *transport, PalNetTransportPeer **peers, s32 count, u16 flags, PalNetSpans *spans)
{
    PalNetSpans message;
    TransportHeader header;
    struct {
        TransportHeader header;
        u32 token;
    } metadata;

    s32 i;
    u16 rollback;
    u16 update_counter;
    PalNetTransportPeer **entry;

    metadata.token = 0;
    if (transport == NULL) {
        return 0xD2F2;
    }
    if (peers == NULL || count == 0 || spans == NULL || spans->total == 0) {
        return 2;
    }
    if (transport->capacity < (u32)spans->total) {
        return 2;
    }
    if (transport->mode != 1) {
        flags &= 0x7FFF;
    }
    if (flags & 0x8000) {
        u32 offset = 0;

        for (i = spans->count - 1; i >= 0; i--) {
            func_0011A370(transport->buffer + offset, spans->v[i].data, spans->v[i].size);
            offset += spans->v[i].size;
        }
        metadata.token = D_001681A0->submit(-1, 0xFFFE, transport->buffer, spans->total);
        message.count = 0;
        message.total = 0;
        message.v[message.count].data = transport->buffer;
        message.v[message.count].size = spans->total;
        message.count++;
        message.total += spans->total;
    } else {
        message = *spans;
    }
    rollback = flags & 0x4000;
    update_counter = flags & 0x1000;
    for (i = 0, entry = peers; i < count; i++, entry++) {
        PalNetTransportPeer *peer = (*entry);
        s32 result;

        if (peer == NULL || peer->state != 0xD) {
            continue;
        }
        func_01EBFA50(transport, peer, flags, message.total, &header);
        ((u8 *)&metadata.header)[0] = ((u8 *)&header)[0];
        ((u8 *)&metadata.header)[1] = ((u8 *)&header)[1];
        metadata.header.flags &= 0xF800;
        if (metadata.header.flags & 0x6000) {
            metadata.header.sequence = 4;
        } else {
            metadata.header.sequence = 2;
        }
        if (message.count < 8) {
            message.v[message.count].size = metadata.header.sequence;
            message.v[message.count].data = &header;
            message.count++;
            message.total += metadata.header.sequence;
        }
        result = func_01EBFB30(transport, (*entry)->endpoint, &message, 0x8000, metadata.token);
        message.count--;
        message.total -= message.v[message.count].size;
        if (result != 0 && rollback) {
            (*entry)->sequence--;
            return result;
        }
        if (update_counter) {
            (*entry)->sent++;
        }
    }
    return 0;
}
