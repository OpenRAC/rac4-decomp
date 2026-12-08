/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 316 / disc 312.
 * The packed four-byte transfer and three-input 01EBC2E8 call follow the retail interfaces.
 * Initializing the transmitted reserved byte adds a store that retail lacks. Entry and peer
 * indices must address initialized tables. The allocator and peer views remain provisional.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EBA498__pal nonmatching/pal/net/func_01EBA498.c --diff
 */
#include "pal/net_peers.h"

typedef struct {
    u32 value;
} __attribute__((packed)) PacketWord;

typedef struct {
    u16 tag;
    u8 index;
    u8 reserved;
} PacketHeader;

typedef struct {
    PalNetPeer **peers;
    PalNetPeer *selected[3];
    u32 f10;
    u32 f14;
} PeerEntry;

extern s32 func_01EBC2E8(PalNetPeerState *, PeerEntry *, u32);

/* Records a peer in a packet-selected entry and sends its response. */
s32 func_01EBA498__pal(PalNetPeerState *state, s32 peer, const PacketWord *request)
{
    PacketWord packet;
    PacketHeader response;
    PalNetSpans spans;
    u32 index = peer & 0xFFFF;
    u16 assigned;
    PeerEntry *entries;
    PeerEntry *entry;
    PalNetPeer **table;
    PalNetPeer *slot;
    u32 entry_index;
    s32 result = 2;

    if (state == NULL) {
        return result;
    }
    assigned = state->f1A4;
    result = 0;
    if (assigned >= state->peer_count) {
        return result;
    }
    entries = *(PeerEntry **)((u8 *)state + 0x188);
    packet = *request;
    if (entries == NULL) {
        goto fail;
    }
    entry_index = *((u8 *)&packet + 2);
    entry = (PeerEntry *)((u8 *)entries + (((entry_index << 1) + entry_index) << 3));
    table = entry->peers;
    if (table[assigned] == NULL) {
        goto fail;
    }
    slot = &state->peers[index];
    table[index] = slot;
    entry->f10++;
    result = func_01EBC2E8(state, entry, assigned);
    if (result != 0) {
        return result;
    }
    response.tag = func_01EB8E98(7, 4);
    response.index = *((u8 *)&packet + 2);
    response.reserved = 0;
    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].data = &response;
    spans.v[spans.count].size = sizeof(response);
    spans.total += sizeof(response);
    spans.count++;
    response.reserved = 0;
    result = func_01EBAE58(state, &state->peers[index], 0xF000, &spans);
    if (result != 0) {
        return result;
    }
fail:
    return 0;
}
