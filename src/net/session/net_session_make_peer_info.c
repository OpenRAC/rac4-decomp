/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x24];
    u16 f24;
    u8 pad26[0xE];
    u16 join_number;
    u8 pad36[0x1A];
} NetPeer;

typedef struct {
    u8 pad0[0x184];
    NetPeer *f184;
    u8 pad188[0x5C];
    u32 f1E4 : 8;
} Type2;

typedef struct {
    u16 message_header;
    u8 pad2[2];
    u8 first_address[8];
    u8 second_address[8];
    u16 first_port;
    u16 second_port;
    u16 peer_index;
    u16 local_index;
    u16 join_number;
    u16 f1E;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
} PeerInfoMessage;

extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern void *libc_memset(void *, s32, u32);
extern u16 net_make_message_header(s32, s32);
extern s32 net_peer_group_get_endpoint_address(Type2 *, s32, void *, void *);
extern s32 net_peer_get_address(Type2 *, s32, s32, void *, void *);

/* Fills in a peer's description: its number, the last active peer, its ports and its two addresses. */
s32 net_session_make_peer_info(Type2 *session, u16 peer_index, PeerInfoMessage *info) {
    u8 first_address[16];
    u8 second_address[16];
    u16 local_index = 0xFFFE;
    s32 local_state = 0;
    s32 first_port;
    s32 second_port;
    s32 result;
    NetPeer *peer;
    u8 value;

    net_session_find_joined_peer(session, &local_state, &local_index);
    libc_memset(info, 0, sizeof(PeerInfoMessage));
    info->message_header = net_make_message_header(0, sizeof(PeerInfoMessage));
    info->peer_index = peer_index;
    info->local_index = local_index;
    peer = (NetPeer *)(peer_index * sizeof(NetPeer) + (u32)session->f184);
    value = session->f1E4;
    info->join_number = peer->join_number;
    info->f1E = peer->f24;
    info->f22 = value;
    if (peer_index == local_index) {
        result = net_peer_group_get_endpoint_address(session, 0, first_address, &first_port);
        if (result != 0) {
            return result;
        }
        result = net_peer_group_get_endpoint_address(session, 1, second_address, &second_port);
        if (result != 0) {
            return result;
        }
    } else {
        result = net_peer_get_address(session, peer_index, 0, first_address, &first_port);
        if (result != 0) {
            return result;
        }
        result = net_peer_get_address(session, peer_index, 1, second_address, &second_port);
        if (result != 0) {
            return result;
        }
    }
    __builtin_memcpy(info->first_address, first_address, 8);
    __builtin_memcpy(info->second_address, second_address, 8);
    info->first_port = first_port;
    info->second_port = second_port;
    return result;
}
