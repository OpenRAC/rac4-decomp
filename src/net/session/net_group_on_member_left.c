/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "common.h"
#include "names/net.h"

extern s32 net_relay_get_forward_links(void *, void *, u16, u32);

typedef struct {
    u32 w;
} __attribute__((packed)) Pk4;

/* Removes peer peer_index from the group named by the message and from its relay links, then
   recomputes the links. Returns 2 for a null session. */
s32 net_group_on_member_left(u8 *session, s32 peer_index, Pk4 *message) {
    Pk4 packet;
    s32 result;
    s32 t;
    s32 t3;
    u32 k;
    u32 b;
    s32 i;
    u8 *group;
    u16 local_index;

    i = peer_index & 0xFFFF;
    result = 2;
    if (session != NULL) {
        t = *(s32 *)(session + 0x188);
        packet = *message;
        local_index = *(u16 *)(session + 0x1A4);
        if (t != 0) {
            b = *((u8 *)&packet + 2);
            group = (u8 *)((((b << 1) + b) << 3) + t);
            t = *(s32 *)group;
            if (*(void **)((local_index << 2) + t) != 0) {
                t3 = i << 2;
                k = 0;
                do {
                    if (*(void **)(t3 + t) == ((void **)(group + 4))[k]) {
                        ((void **)(group + 4))[k] = 0;
                    }
                    k += 1;
                } while (k < 3);
                if (*(void **)(t3 + t) != 0) {
                    *(void **)(t3 + t) = 0;
                    *(s32 *)(group + 0x10) = *(s32 *)(group + 0x10) - 1;
                }
                result = net_relay_get_forward_links(session, group, local_index, k);
                if (result != 0) {
                    return result;
                }
            }
        }
        result = 0;
    }
    return result;
}
