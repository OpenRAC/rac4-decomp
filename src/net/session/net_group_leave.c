/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern s32 net_session_send_to_peers(void *c, void *arg1, u32 n, u16 d, void *e5);

typedef struct {
    void *p;
    s32 n;
} LeaveMessageSpan;

typedef struct {
    LeaveMessageSpan v[8];
    s32 total;
    s32 count;
} LeaveMessageSpanList;

typedef struct {
    u32 *members;
    u8 f4[0xC];
    void *member_count;
    u32 f14;
} Type3;

/* Leaves group arg1: tells the peers when the local peer is in the session, then empties the
   group's members and relay links and restores its default mode. */
s32 net_group_leave(u8 *session, s32 group_index) {
    struct { u16 f0; u8 f2; u8 f3; } msg;
    LeaveMessageSpanList spans;
    u16 local_index;
    s32 local_state;
    u8 group;
    Type3 *group_entry;
    u32 i;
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
    group_entry = *(Type3 **)(session + 0x188) + group;
    net_session_find_joined_peer(session, &local_state, &local_index);
    if (local_index < *(u16 *)(session + 0x19C)) {
        if (*(u8 *)(session + 0x18C) == group) {
            *(u8 *)(session + 0x18C) = 0xFF;
        }
        msg.f0 = net_make_message_header(8, 4);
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
    }
    for (i = 0; i < *(u16 *)(session + 0x19C); i++) {
        group_entry->members[i] = 0;
    }
    libc_memset(group_entry->f4, 0, 0xC);
    group_entry->member_count = NULL;
    group_entry->f14 = *(u32 *)(session + 0x1DC);
    return 0;
}
