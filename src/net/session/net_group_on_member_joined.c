/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u8 pad[2]; u8 idx; u8 pad3; } Head;
typedef struct { u8 pad[0x50]; } Rec;
typedef struct {
    Rec **member_peers;
    u8 pad4[0xC];
    s32 member_count;
    u8 pad14[4];
} Entry;
typedef struct {
    u8 pad0[0x184];
    Rec *peers;
    Entry *groups;
    u8 pad18C[0x10];
    u16 peer_capacity;
    u8 pad19E[6];
    u16 local_index;
} NetSession;

extern u16 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_relay_get_forward_links(NetSession *, Entry *, s32);
extern s32 net_session_send_to_peer(NetSession *, void *, s32, IovList *);

/* Adds peer slot to the group named by the message when the local peer is a member, recomputes
   the relay links and answers the newcomer. Returns 0 or the error. */
s32 net_group_on_member_joined(NetSession *session, u16 peer_index, Head *message)
{
    Head h;
    struct { u16 f0; u8 f2; u8 f3; } msg;
    IovList l;
    /* FAKEMATCH: the first value is never read. It puts the first mention of e in front of the block that sets it, so
     * cse takes e for its uses there and gcse joins the two addresses by a copy (daddu $t0, $v0), as on the disc. */
    Entry *group = NULL;
    Rec **members;
    Rec *peer;
    s32 result;
    u16 local_index;

    if (session == NULL) {
        return 2;
    }
    local_index = session->local_index;
    if (local_index >= session->peer_capacity) {
        return 0;
    }
    h = *message;
    if (session->groups != NULL) {
        members = session->groups[h.idx].member_peers;
        if (members[local_index] != NULL) {
            group = &session->groups[h.idx];
            peer = &session->peers[peer_index];
            group->member_peers[peer_index] = peer;
            group->member_count++;
            result = net_relay_get_forward_links(session, group, local_index);
            if (result != 0) {
                return result;
            }
            msg.f0 = net_make_message_header(7, 4);
            msg.f2 = h.idx;
            l.count = 0;
            l.total = 0;
            l.v[l.count].p = &msg;
            l.v[l.count].n = 4;
            l.total += 4;
            l.count++;
            result = net_session_send_to_peer(session, &session->peers[peer_index], 0xF000, &l);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
