/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_group_leave(u8 *, s32);
extern void net_session_find_joined_peer(u8 *, s32 *, u16 *);

/* Leaves every group that lists the local peer as a member. Returns 2 for a null session, else 0
   or the first error. */
s32 net_groups_leave_all(u8 *session) {
    u16 local_index;
    s32 local_state;
    u32 i;
    s32 result;

    local_state = 0;
    local_index = 0xFFFE;
    if (session == 0) {
        return 2;
    }
    if (*(s32 *)(session + 0x188) != 0) {
        net_session_find_joined_peer(session, &local_state, &local_index);
        if (local_index < *(u16 *)(session + 0x19C) && local_index != 0xFFFE) {
            i = 0;
            goto test;
        body:
            if (*(s32 *)(local_index * 4 + *(s32 *)(i * 0x18 + *(s32 *)(session + 0x188))) != 0) {
                result = net_group_leave(session, i & 0xFF);
                if (result != 0) {
                    return result;
                }
            }
            i++;
        test:
            if (i < *(u32 *)(session + 0x1D8)) {
                goto body;
            }
        }
    }
    return 0;
}
