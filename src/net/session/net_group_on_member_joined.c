/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u8 pad[2]; u8 idx; u8 pad3; } Head;
typedef struct { u8 pad[0x50]; } Rec;
typedef struct {
    Rec **f0;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[4];
} Entry;
typedef struct {
    u8 pad0[0x184];
    Rec *f184;
    Entry *f188;
    u8 pad18C[0x10];
    u16 f19C;
    u8 pad19E[6];
    u16 f1A4;
} Type1;

extern u16 net_make_message_header(s32 arg0, s32 arg1);
extern s32 func_01EBC2E8(Type1 *, Entry *, s32);
extern s32 net_session_send_to_peer(Type1 *, void *, s32, IovList *);

/* Adds peer slot to the group named by the message when the local peer is a member, recomputes
   the relay links and answers the newcomer. Returns 0 or the error. */
s32 net_group_on_member_joined(Type1 *session, u16 peer_index, Head *message)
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
    local_index = session->f1A4;
    if (local_index >= session->f19C) {
        return 0;
    }
    h = *message;
    if (session->f188 != NULL) {
        members = session->f188[h.idx].f0;
        if (members[local_index] != NULL) {
            group = &session->f188[h.idx];
            peer = &session->f184[peer_index];
            group->f0[peer_index] = peer;
            group->f10++;
            result = func_01EBC2E8(session, group, local_index);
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
            result = net_session_send_to_peer(session, &session->f184[peer_index], 0xF000, &l);
            if (result != 0) {
                return result;
            }
        }
    }
    return 0;
}
