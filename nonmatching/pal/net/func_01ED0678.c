/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 676 / disc 824.
 *
 * Best defined draft p1.c. Stock PAL verdict SIZE ours 676 / disc 824 after
 * one check. The draft uses PalNetSpans, keeps the two notice destinations
 * separate and types the three backend calls from their published providers.
 * The remaining size difference includes the compiler folding the fresh
 * descriptor's count and omitting the associated checked-append setup at
 * 0x18C and 0x20C. The temporary layout, branch-likely slots and shared
 * return paths also differ. Neither placement nor relocation certification
 * was attempted for this nonmatching object.
 *
 * The first header is eight bytes at sp+0. The backend publisher
 * func_01EB6978 installs func_01EB7288 at slot +0x14, func_01EB72B0 at
 * +0x18 and func_01EB8B08 at +0x70. The +0x14 provider writes a halfword
 * to the header. The caller initializes byte +2 and the word at +4, while
 * byte +3 has no producer. Both notice paths advertise the full eight-byte
 * header. func_01EA0EB8 forwards the span to the backend; the +0x48
 * provider func_01EB81C0 can forward it to func_01EBAEE0 and func_01EBE908,
 * whose span copy reads the declared length. The safe draft initializes the
 * reserved byte explicitly. It also bounds the eight-word bitset before
 * passing the request downstream. An identified producer for the transmitted
 * byte and a verified peer-count bound are necessary before adopting an
 * exact candidate. The +0x14 and +0x18 ABI is one transport context and a
 * halfword output. The +0x70 ABI additionally takes the slot and writes a
 * word output. D_00167F3C is the canonical table pointer at PAL main
 * 0x00167FBC. Canonicalizing the currently duplicated callback declarations
 * and the 01ED2458/01ED0BE0 session and channel types remains integration work.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01ED0678 nonmatching/pal/net/func_01ED0678.c --diff
 */
#include "pal/net_peers.h"
#include "net_word_pair.h"

typedef struct {
    u16 address;
    u8 slot;
    u8 reserved;
    s32 identity;
} SessionNoticeHeader;

typedef struct {
    s32 status;
    u32 destination;
    u32 bits[8];
    s32 first;
    s32 limit;
} SessionNoticeRequest;

typedef struct SessionChannel {
    u32 peerCount;
    u8 pad04[0x10];
    u32 keyCount;
    u8 pad18[0x60];
    u8 slot;
    u8 pad79[3];
    s32 pending;
    u32 state[2];
    u8 pad88[4];
    u16 *peers;
} SessionChannel;

typedef struct {
    u8 pad00[0x404];
    s32 identity;
    u8 pad408[0x6C];
    PalNetPeerState *handle;
} SessionControl;

typedef struct {
    u8 pad00[0x14];
    s32 (*getLocal)(PalNetPeerState *, u16 *);
    s32 (*getActive)(PalNetPeerState *, u16 *);
    u8 pad1C[0x54];
    s32 (*getCount)(PalNetPeerState *, u8, s32 *);
} SessionBackend;

extern SessionBackend *D_00167F3C;
extern SessionChannel *func_01ED2458(SessionControl *);
extern s32 func_01EA42D8(s32);
extern u16 *func_01ED0BE0(SessionControl *, u32);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9FFD8(void *, s32);
extern s32 func_01EA0EB8(s8, u8 *, u8 *, void *);

/* Builds a session notice and selects its destination from the local and active addresses. */
s32 func_01ED0678(SessionControl *session)
{
    SessionNoticeHeader header;
    u8 mark[2];
    SessionNoticeRequest request;
    PalNetSpans spans;
    u16 active;
    s32 count;
    SessionChannel *channel;
    u16 *keys;
    u32 i;
    s32 ready;
    s32 result;
    s32 next;
    PalNetSpan *span;

    channel = func_01ED2458(session);
    if (channel == NULL)
        return 0x1E;
    result = func_01EA42D8(D_00167F3C->getLocal(session->handle, &header.address));
    if (result != 0)
        return result;
    header.slot = channel->slot;
    header.reserved = 0;
    header.identity = session->identity;
    result = func_01EA42D8(D_00167F3C->getActive(session->handle, &active));
    if (result != 0)
        return result;
    result = func_01EA42D8(D_00167F3C->getCount(session->handle, channel->slot, &count));
    if (result != 0)
        return result;

    if (header.address == active) {
        keys = func_01ED0BE0(session, header.slot);
        if (keys == NULL)
            return 0x1E;
        ready = channel->keyCount + 1U == (u32)count;
        if (!ready) {
            for (i = 0; i < channel->keyCount; i++) {
                if (keys[i] == 0xFFFEU) {
                    ready = 1;
                    break;
                }
            }
            if (!ready)
                return 0;
        }
        channel->pending = 1;
        func_01EAB270(channel->state);
        mark[1] = 0x1F;
        spans.count = 0;
        spans.total = 0;
        mark[0] = 0;
        spans.v[0].size = sizeof(header);
        spans.v[0].data = &header;
        next = spans.count + 1;
        spans.total += sizeof(header);
        spans.count = next;
        if (next < 8) {
            span = &spans.v[next];
            span->size = sizeof(mark);
            span->data = mark;
            spans.total += sizeof(mark);
            spans.count++;
        }
        func_0011A518(&request, 0, sizeof(request));
        request.destination = 0x100;
        if (channel->peerCount > sizeof(request.bits) * 8U)
            return 0x1E;
        request.limit = channel->peerCount;
        for (i = 0; i < channel->peerCount; i++) {
            if (channel->peers[i] != 0xFFFEU)
                func_01E9FFD8(request.bits, channel->peers[i]);
        }
        return func_01EA0EB8(0x50, (u8 *)session, (u8 *)&request, &spans);
    }

    mark[1] = 0x1E;
    spans.count = 0;
    spans.total = 0;
    mark[0] = 0;
    spans.v[0].size = sizeof(header);
    spans.v[0].data = &header;
    next = spans.count + 1;
    spans.total += sizeof(header);
    spans.count = next;
    if (next < 8) {
        span = &spans.v[next];
        span->size = sizeof(mark);
        span->data = mark;
        spans.total += sizeof(mark);
        spans.count++;
    }
    func_0011A518(&request, 0, sizeof(request));
    request.destination = active;
    request.limit = channel->peerCount;
    return func_01EA0EB8(0x10, (u8 *)session, (u8 *)&request, &spans);
}
