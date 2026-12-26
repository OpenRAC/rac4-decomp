/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern s32 net_session_send_to_peers(void *c, void *arg1, u32 n, u16 d, void *e5);
typedef struct {
    void *p;
    s32 n;
} JoinMessageSpan;
typedef struct {
    JoinMessageSpan v[8];
    s32 total;
    s32 count;
} JoinMessageSpanList;
typedef struct {
    u32 *members;
    u8 f4[0xC];
    void *member_count;
    u32 f14;
} Type3;

/* Joins group arg1: empties its member table, enters the local peer and tells the others. While
   the local peer is not yet connected (state not 8 or 9), only remembers the group number for
   later. */
s32 net_group_join(u8 *session, s32 group_index) {
    struct { u16 f0; u8 f2; u8 f3; } msg;
    JoinMessageSpanList spans;
    u16 local_index;
    s32 local_state;
    u8 group;
    Type3 *group_entry;
    u32 i;
    u32 max_peers;
    u32 *members;
    s32 result;

    group = group_index;
    local_index = 0xFFFE;
    local_state = 0;
    if (session == NULL) {
        return 2;
    }
    if (group >= *(u32 *)(session + 0x1D8)) {
        return 2;
    }
    if (*(Type3 **)(session + 0x188) == NULL) {
        return 3;
    }
    net_session_find_joined_peer(session, &local_state, &local_index);
    if (local_index < *(u16 *)(session + 0x19C) && (u32)(local_state - 8) < 2) {
        i = 0;
        group_entry = *(Type3 **)(session + 0x188) + group;
        max_peers = *(u16 *)(session + 0x19C);
        members = group_entry->members;
        /* A loop of labels, as in the neighbouring files: any loop statement here moves the load of the count forward. */
        goto check;
    clear:
        members[i++] = 0;
    check:
        if (i < max_peers) {
            goto clear;
        }
        for (i = 0; i < 3; i++) {
            ((u32 *)group_entry->f4)[i] = 0;
        }
        group_entry->member_count = (void *)1;
        group_entry->members[local_index] = (u32)(*(u8 **)(session + 0x184) + local_index * 0x50);
        msg.f0 = net_make_message_header(6, 4);
        msg.f2 = group;
        spans.count = 0;
        spans.total = 0;
        spans.v[spans.count].p = &msg;
        spans.v[spans.count].n = 4;
        spans.total += 4;
        spans.count++;
        result = net_session_send_to_peers(session, 0, 0, 0xF000, &spans);
        if (result != 0 && result != 0xD2F3) {
            return result;
        }
    } else {
        *(u8 *)(session + 0x18C) = group;
    }
    return 0;
}
