/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
extern u16 net_make_message_header(s32 arg0, s32 arg1);
extern s32 net_session_send_to_peers(void *, s32, s32, u16, IovList *);

/* Sets the value (0 to 3) kept for member `member` of group arg1 and sends it to the peers. */
s32 net_group_set_member_value(u8 *session, s32 group_index, s32 member, u32 value) {
    struct { u16 f0; u8 f2; u16 f4; u32 f8; } msg;
    IovList spans;
    u8 group;
    u16 member_index;
    s32 status;
    s32 result;

    group = group_index;
    member_index = member;
    status = 0;
    if (session == NULL) {
        return 2;
    }
    if (group >= *(u32 *)(session + 0x1D8)) {
        return 2;
    }
    if (*(u8 **)(session + 0x188) == NULL) {
        return 3;
    }
    if (member_index >= *(u16 *)(session + 0x19C)) {
        return 2;
    }
    if (value < 4) {
        u8 *members = *(u8 **)(*(u8 **)(session + 0x188) + group * 0x18);
        u8 *peer = *(u8 **)(members + member_index * 4);
        *(u32 *)(peer + 0x48) = value;
        msg.f0 = net_make_message_header(9, 0xC);
        msg.f2 = group;
        msg.f4 = member_index;
        msg.f8 = value;
        spans.count = 0;
        spans.total = 0;
        spans.v[spans.count].p = &msg;
        spans.v[spans.count].n = 0xC;
        spans.total += 0xC;
        spans.count++;
        result = net_session_send_to_peers(session, 0, 0, 0xF000, &spans);
        if (result != 0) {
            return result;
        }
    } else {
        status = 2;
    }
    return status;
}
