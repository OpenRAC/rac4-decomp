/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u8 b[4]; } __attribute__((packed)) Pk4;

extern s32 net_relay_get_forward_links(u8 *, u8 *, u16);

/* Adds peer peer_index to the group named by the message, when the local peer is a member and the slot
   is empty, and recomputes the relay links. */
s32 net_group_on_member_reply(u8 *session, s32 peer_index, Pk4 *message) {
    Pk4 packet;
    s32 result;
    s32 table;
    void **members;
    u8 **slot;
    s32 i;
    s32 member_count;
    u8 *group;
    u16 local_index;

    i = peer_index & 0xFFFF;
    result = 2;
    if (session != NULL) {
        table = *(s32 *)(session + 0x188);
        packet = *message;
        local_index = *(u16 *)(session + 0x1A4);
        if (table != 0) {
            group = (u8 *)(packet.b[2] * 0x18 + table);
            members = *(void ***)group;
            if (members[local_index] != 0) {
                slot = (void *)((i << 2) + (s32)members);
                if (*slot == 0) {
                    member_count = *(s32 *)(group + 0x10);
                    *slot = *(u8 **)(session + 0x184) + i * 0x50;
                    *(s32 *)(group + 0x10) = member_count + 1;
                    result = net_relay_get_forward_links(session, group, local_index);
                    if (result != 0) {
                        return result;
                    }
                }
            }
        }
        result = 0;
    }
    return result;
}
