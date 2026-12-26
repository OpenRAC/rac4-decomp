/* cflags: @ee296 -O2 -G0 -falign-loops=1 -falign-jumps=1 */
#include "pal/net_peers.h"
#include "names/net.h"

typedef struct { u8 pad[0x20]; u16 f20; u16 f22; } PeerInfoMessage;
extern s32 net_session_make_peer_info(void *a0, u16 key, void *buf);

/* Sends the description of peer peer_index to every peer marked in its pending bit set and clears the
   marks, peer peer_index itself last. */
s32 net_session_send_peer_info(void *session, u16 peer_index, u32 word_count) {
    PeerInfoMessage info;
    PalNetSpans spans;
    u8 *peer;
    u32 *p;
    u32 key;
    u32 s4;
    u32 s1;
    u32 bit;
    u32 sp84;
    u32 sp88;
    u32 sp8C;
    s32 result;

    key = peer_index & 0xFFFF;
    sp84 = 0;
    sp88 = 0;
    sp8C = 0;
    peer = *(u8 **)((u8 *)session + 0x184) + (((key << 2) + key) << 4);
    if ((*(u32 **)(peer + 0x4C))[0] != 0) {
    result = net_session_make_peer_info(session, key, &info);
    if (result != 0) {
        return result;
    }
    spans.count = 0;
    spans.v[spans.count].data = &info;
    spans.total = 0;
    spans.v[spans.count].size = sizeof(info);
    spans.total += sizeof(info);
    spans.count++;
    s4 = 1;
    if (word_count > s4) {
        do {
            s1 = 0;
            do {
                bit = 1 << s1;
                if (bit & (*(u32 **)(peer + 0x4C))[s4]) {
                    u32 idx;
                    u8 *other;
                    idx = (((s4 - 1) << 5) + s1) & 0xFFFF;
                    if (idx == key) {
                        sp88 = s1;
                        sp8C = 1;
                        sp84 = s4;
                    } else {
                        other = (u8 *)((((idx << 2) + idx) << 4) + *(u32 *)((u8 *)session + 0x184));
                        info.f20 = *(u16 *)(other + 0x34);
                        net_session_send_to_peer(session, (PalNetPeer *)other, 0xF000, &spans);
                        (*(u32 **)(peer + 0x4C))[s4] &= ~bit;
                        (*(u32 **)(peer + 0x4C))[0] -= 1;
                    }
                }
                s1 += 1;
            } while (s1 < 0x20);
            s4 += 1;
        } while (s4 < word_count);
    }
    if (sp8C != 0) {
        u32 idx;
        u8 *other;
        idx = ((((sp84 - 1) << 5) + sp88) & 0xFFFF);
        other = (u8 *)((((idx << 2) + idx) << 4) + *(u32 *)((u8 *)session + 0x184));
        bit = 1 << sp88;
        info.f20 = *(u16 *)(other + 0x34);
        net_session_send_to_peer(session, (PalNetPeer *)other, 0xF000, &spans);
        p = *(u32 **)(peer + 0x4C);
        p[sp84] &= ~bit;
        p[0] -= 1;
    }
    }
    return 0;
}
