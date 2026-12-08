/* cflags: @ee296 -O1 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 468 / disc 492.
 *
 * Best completed candidate p2.c, SIZE 448/492. Reused the shared PalNetSpans layout and the
 * nearby 01EBE4D8 header handling. Stock EE296 drops the embedded endpoint null check and
 * folds the initialized span count, freeing a saved register and changing the frame from 0xF0
 * to 0xE0. The emitted endpoint check compares peer against -0x14 in retail. Retaining it with
 * a fabricated pointer or address-based alias would violate the C rules. The record's +0x30
 * global callback needs a provider-signature check. In p1-p2 the provisional D_00168220 name
 * is PAL spelling; p3 tests the canonical D_001681A0, corroborated by the same PAL global
 * referenced by exact 01EC7878. p3.c produced 468/492 at -O1 with the canonical global
 * spelling. The saved derived endpoint and initial CFG remain unresolved.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EC0DB8 nonmatching/pal/net/func_01EC0DB8.c --diff
 */
#include "pal/net_peers.h"

typedef struct {
    u16 flags;
    u16 sequence;
} TransportHeader;

typedef struct {
    s32 state;
    u8 pad04[0x10];
    u16 flags;
} TransportPending;

struct PalNetTransportPeer {
    u8 pad00[0x14];
    u8 endpoint[0xC];
    TransportPending *pending;
    u8 pad24[0x38];
    u16 token;
    u8 pad5E[6];
    u16 sequence;
    u8 pad66[0xE];
    void *metadata;
};

typedef struct {
    u8 pad00[4];
    s32 mode;
    u8 pad08[0x70];
    u16 token;
} Transport;

typedef struct {
    u32 command;
    u8 version;
    u8 result;
    u16 peerToken;
    u16 transportToken;
    u8 metadata[0x40];
} TransportRecord;

typedef struct {
    u8 pad00[0x30];
    void (*f30)(s32, void *, u8 *);
} TransportMethods;

extern TransportMethods *D_001681A0;
extern void func_01EB6250(void *);
extern void func_01EBFA50(Transport *, PalNetTransportPeer *, u16, s32, TransportHeader *);
extern s32 func_01EBFB30(Transport *, void *, PalNetSpans *, s32, s32);

s32 func_01EC0DB8(Transport *transport, PalNetTransportPeer *peer)
{
    TransportHeader header;
    PalNetSpans spans;
    TransportRecord record;
    TransportHeader info;
    TransportPending *pending = peer->pending;
    s32 length;
    u16 flags;
    s32 result;
    if (pending != NULL && pending->state != 0) {
        if (!(pending->flags & 0x800)) {
            return 0;
        }
        func_01EB6250(peer->endpoint);
        peer->sequence--;
    }
    record.command = 0x020A0013;
    record.version = 2;
    record.result = 0;
    record.peerToken = peer->token;
    record.transportToken = transport->token;
    if (transport->mode == 1) {
        D_001681A0->f30(-1, peer->metadata, record.metadata);
        length = 0x4A;
        flags = 0xC000;
    } else {
        length = 0xA;
        flags = 0x4000;
    }
    func_01EBFA50(transport, peer, flags, length, &header);
    ((u8 *)&info)[0] = ((u8 *)&header)[0];
    ((u8 *)&info)[1] = ((u8 *)&header)[1];
    info.flags &= 0xF800;
    info.sequence = info.flags & 0x6000 ? 4 : 2;
    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].size = length;
    spans.v[spans.count].data = &record;
    spans.total += length;
    spans.count++;
    if (spans.count < 8) {
        spans.v[spans.count].size = info.sequence;
        spans.v[spans.count].data = &header;
        spans.total += info.sequence;
        spans.count++;
    }
    result = func_01EBFB30(transport, peer->endpoint, &spans, 0x8800, 0);
    if (result != 0) {
        peer->sequence--;
    }
    return result;
}
