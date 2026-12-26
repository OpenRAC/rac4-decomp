/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 state; s32 first_link; s32 second_link; s32 first_link_up; s32 second_link_up; s32 peer_value; s32 uses_broadcast; u8 pad1C[0x3E - 0x1C]; u16 send_sequences[4]; u8 pad46[0x50 - 0x46]; } Item_50;
typedef struct { Item_50 **member_peers; Item_50 *relay_peers[3]; s32 member_count; s32 relay_mode; } Group_18;
typedef struct {
    s32 endpoint;
    u8 pad4[0x184 - 4];
    Item_50 *peers;
    Group_18 *groups;
    u8 pad18C[0x190 - 0x18C];
    Item_50 **target_peers;
    u8 pad194[0x19C - 0x194];
    u16 peer_capacity;
    u8 pad19E[0x1D8 - 0x19E];
    u32 group_capacity;
} Ctx_1DC;
typedef struct { u16 message_header; u16 sequence; u16 sender_index; u8 group_and_stream; u8 priority_and_flags; } Msg_8;
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 dme_write_u8(u8 *arg0, s32 arg1);
extern s32 net_session_send_to_peers(void *c, Item_50 **arg1, u32 n, u16 d, s32 e5);

static inline void iov_push(IovList *l, void *p, s32 n) {
    if (l->count < 8) {
        l->v[l->count].p = p;
        l->v[l->count].n = n;
        l->total += n;
        l->count++;
    }
}

// Builds an 8-byte header for record group_index/sub, pushes it on l and sends it to the group's peers (mode 1) or to every other member (mode 0).
s32 net_group_send(Ctx_1DC *session, u8 group_index, u8 stream, u16 send_flags, u8 priority, IovList *spans) {
    Msg_8 msg;
    u16 local_index;
    s32 local_state;
    Group_18 *group;
    u32 count;
    u32 j;

    local_index = 0xFFFE;
    local_state = 0;
    if (session == NULL) {
        return 2;
    }
    if (group_index >= session->group_capacity) {
        return 2;
    }
    if (stream >= 4) {
        return 2;
    }
    if (spans == NULL) {
        return 2;
    }
    net_session_find_joined_peer(session, &local_state, &local_index);
    if (local_index >= session->peer_capacity) {
        return 0xD4ED;
    }
    if (session->groups != NULL) {
        group = &session->groups[group_index];
        dme_write_le16((u8 *)&msg.message_header, net_make_message_header(11, (u16)(spans->total + 8)));
        dme_write_le16((u8 *)&msg.sequence, session->peers[local_index].send_sequences[stream]++);
        dme_write_le16((u8 *)&msg.sender_index, local_index);
        dme_write_u8(&msg.group_and_stream, (u8)(group_index | (stream << 6)));
        dme_write_u8(&msg.priority_and_flags, ((priority & 0xF) << 4) | (send_flags & 0xF));
        iov_push(spans, &msg, 8);
        if (&session->peers[local_index] != group->member_peers[local_index]) {
            return 0xD4EE;
        }
        if (group->relay_mode == 1) {
            Item_50 *peers[3];

            count = 0;
            for (j = 0; j < 3; j++) {
                if (group->relay_peers[j] != NULL) {
                    peers[count++] = group->relay_peers[j];
                }
            }
            net_session_send_to_peers(session, peers, count, send_flags, (s32)spans);
            return 0;
        }
        if (group->relay_mode == 0) {
            count = 0;
            j = 0;
            if (session->peer_capacity != 0) {
                do {
                    if (j != local_index && group->member_peers[j] != NULL) {
                        session->target_peers[count++] = group->member_peers[j];
                    }
                } while (++j < session->peer_capacity);
            }
            net_session_send_to_peers(session, session->target_peers, count, send_flags, (s32)spans);
        }
    }
    return 0;
}
