/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
extern u16 net_make_message_header(s32 arg0, s32 arg1);
extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern s32 net_session_send_to_peers(void *, s32, s32, u16, IovList *);

/* Host only (local state 9): stores mode 0 or 1 in group arg1 and tells all peers. Returns 0, 2
   for bad arguments, 3 without a group table, 0xD4ED when not the host, or the send error. */
s32 net_group_set_mode(u8 *session, s32 group_index, u32 mode) {
    struct { u16 f0; u8 f2; u32 f4; } msg;
    IovList spans;
    u16 local_index;
    s32 local_state;
    u8 group;

    group = group_index;
    local_index = 0xFFFE;
    local_state = 0;
    if (session == NULL) {
        return 2;
    }
    if (group >= *(u32 *)(session + 0x1D8)) {
        return 2;
    }
    if (*(u8 **)(session + 0x188) == NULL) {
        return 3;
    }
    net_session_find_joined_peer(session, &local_state, &local_index);
    if (local_state != 9) {
        return 0xD4ED;
    }
    if (mode < 2) {
        *(u32 *)(*(u8 **)(session + 0x188) + group * 0x18 + 0x14) = mode;
        msg.f0 = net_make_message_header(5, 8);
        msg.f2 = group;
        msg.f4 = mode;
        spans.count = 0;
        spans.total = 0;
        spans.v[spans.count].p = &msg;
        spans.v[spans.count].n = 8;
        spans.total += 8;
        spans.count++;
        return net_session_send_to_peers(session, 0, 0, 0xF000, &spans);
    }
    return 2;
}
