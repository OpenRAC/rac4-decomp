/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u16 f8; } Header;
typedef struct { u8 pad0[0x36]; u16 f36[4]; u8 pad3E[0x50 - 0x3E]; } Slot;
typedef struct { Slot **f0; Slot *f4[3]; u8 pad10[4]; s32 f14; } Entry;
typedef struct Conn {
    u8 pad0[0x184];
    Slot *f184;
    Entry *f188;
    u8 pad18C[0x1EC - 0x18C];
    void (*f1EC)(u16, u8, s32, u8, u16, u8 *, s32, s32);
    u8 pad1F0[0x218 - 0x1F0];
    s32 f218;
} Conn;

extern s32 func_01EA9800(u8 *, u8 *);
extern s32 dme_read_le16(u8 *, u16 *);
extern s32 net_session_send_to_peers(void *, Slot **, u32, u16, IovList *);

/* Takes a packet that peer source sent on for another one: passes it to the peers behind this side unless its
 * number is old, then gives its contents to the callback and keeps its number. */
s32 net_group_on_data(Conn *session, u16 sender, u8 *data, s32 size) {
    s32 relay_mode = 1;
    Header h;
    Slot *targets[4];
    IovList spans;
    u8 priority;
    Entry *group;
    Slot *link_peer;
    Slot *origin;
    s32 kind;
    s32 target_count = 0;
    u32 i;
    u16 *last_sequence;

    spans.count = 0;
    spans.total = 0;
    spans.v[spans.count].p = data;
    spans.v[spans.count].n = size;
    spans.total += size;
    spans.count++;
    dme_read_le16(data + 2, &h.f2);
    dme_read_le16(data + 4, &h.f4);
    func_01EA9800(data + 6, &h.f6);
    kind = h.f6 >> 6;
    h.f6 &= 0x3F;
    func_01EA9800(data + 7, &priority);
    h.f8 = priority & 0xF;
    priority = (priority & 0xF0) >> 4;
    data += 8;
    size -= 8;
    if (session->f188 != NULL) {
        group = &session->f188[h.f6];
        if (group->f0[sender] != &session->f184[sender]) {
            return 0;
        }
        if (group->f14 == relay_mode) {
            origin = (Slot *)(h.f4 * sizeof(Slot) + (s32)session->f184);
            last_sequence = (u16 *)(kind * 2 + (s32)origin) + 0x1B;
            if ((s16)(*last_sequence - h.f2) >= 0) {
                if (*last_sequence >= 0x7FFF || (s16)h.f2 >= 0) {
                    return 0;
                }
                *last_sequence = h.f2;
            }
            for (i = 0; i < 3; i++) {
                link_peer = group->f4[i];
                if (link_peer != &session->f184[sender] && link_peer != &session->f184[h.f4] && link_peer != NULL) {
                    targets[target_count++] = link_peer;
                }
            }
            if (target_count != 0) {
                net_session_send_to_peers(session, targets, target_count, h.f8, &spans);
            }
        }
        session->f1EC(h.f4, h.f6, kind, priority, h.f2, data, size, session->f218);
        session->f184[h.f4].f36[kind] = h.f2;
    }
    return 0;
}
