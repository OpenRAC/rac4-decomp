/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetPeerSlot {
    s32 state;
    s32 first_connection;
    s32 second_connection;
    u8 pad[0x34 - 0xC];
    u16 f34;
} NetPeerSlot;

typedef struct NetPeerGroup {
    u8 pad[0x184];
    NetPeerSlot *peers;
    u8 pad2[0x1A2 - 0x188];
    s16 host_index;
    s16 local_index;
    u8 pad3[0x1E0 - 0x1A6];
    u16 f1E0;
} NetPeerGroup;

typedef struct DType {
    u8 pad[0x24];
    s32 (*f24)(s32, s32, void *);
    u8 pad2[0x54 - 0x28];
    void (*f54)(void *);
} DType;

extern DType *net_callbacks;
extern void net_session_find_joined_peer(void *, s32 *, u16 *);

/* Resets peer slot 0 to state 9 and clears the group's local indices, then sends a notice
   through the callback table when one is set. Stores -2 or 0 in *out_index; returns 0, 2 for NULL or
   0xD4E7 when `net_session_find_joined_peer` finds it set. */
s32 net_peer_group_start_as_host(NetPeerGroup *group, s16 *out_index) {
    s32 buf[16];
    u16 sp40;
    s32 sp44;
    NetPeerSlot *peer;

    sp40 = 0xFFFE;
    sp44 = 0;
    if (out_index == NULL) return 2;
    *out_index = -2;
    if (group == NULL) return 2;
    net_session_find_joined_peer(group, &sp44, &sp40);
    if (sp44 != 0) return 0xD4E7;
    peer = group->peers;
    peer->f34 = group->f1E0;
    *out_index = 0;
    peer->state = 9;
    peer->second_connection = 0;
    group->local_index = 0;
    group->host_index = 0;
    peer->first_connection = 0;
    if (net_callbacks != NULL) {
        net_callbacks->f54(buf);
        net_callbacks->f24(-1, 0, buf);
    }
    return 0;
}
