/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 sequence; u16 sender_index; u8 group_and_stream; u16 send_flags; } Header;
typedef struct { u8 pad0[0x36]; u16 received_sequences[4]; u8 pad3E[0x50 - 0x3E]; } Slot;
typedef struct { Slot **member_peers; Slot *relay_peers[3]; u8 pad10[4]; s32 relay_mode; } Entry;
typedef struct Conn {
    u8 pad0[0x184];
    Slot *peers;
    Entry *groups;
    u8 pad18C[0x1EC - 0x18C];
    void (*group_data_callback)(u16, u8, s32, u8, u16, u8 *, s32, s32);
    u8 pad1F0[0x218 - 0x1F0];
    s32 callback_context;
} Conn;

extern s32 dme_read_u8(u8 *, u8 *);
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
    dme_read_le16(data + 2, &h.sequence);
    dme_read_le16(data + 4, &h.sender_index);
    dme_read_u8(data + 6, &h.group_and_stream);
    kind = h.group_and_stream >> 6;
    h.group_and_stream &= 0x3F;
    dme_read_u8(data + 7, &priority);
    h.send_flags = priority & 0xF;
    priority = (priority & 0xF0) >> 4;
    data += 8;
    size -= 8;
    if (session->groups != NULL) {
        group = &session->groups[h.group_and_stream];
        if (group->member_peers[sender] != &session->peers[sender]) {
            return 0;
        }
        if (group->relay_mode == relay_mode) {
            origin = (Slot *)(h.sender_index * sizeof(Slot) + (s32)session->peers);
            last_sequence = (u16 *)(kind * 2 + (s32)origin) + 0x1B;
            if ((s16)(*last_sequence - h.sequence) >= 0) {
                if (*last_sequence >= 0x7FFF || (s16)h.sequence >= 0) {
                    return 0;
                }
                *last_sequence = h.sequence;
            }
            for (i = 0; i < 3; i++) {
                link_peer = group->relay_peers[i];
                if (link_peer != &session->peers[sender] && link_peer != &session->peers[h.sender_index] && link_peer != NULL) {
                    targets[target_count++] = link_peer;
                }
            }
            if (target_count != 0) {
                net_session_send_to_peers(session, targets, target_count, h.send_flags, &spans);
            }
        }
        session->group_data_callback(h.sender_index, h.group_and_stream, kind, priority, h.sequence, data, size, session->callback_context);
        session->peers[h.sender_index].received_sequences[kind] = h.sequence;
    }
    return 0;
}
