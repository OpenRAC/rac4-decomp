/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u8 bytes[8];
} Address;

typedef struct {
    u8 pad00[0x24];
    u16 value;
    u8 pad26[0xE];
    u16 sequence;
    u8 pad36[0x1A];
} Peer; /* 0x50 */

typedef struct {
    u8 pad00[0x184];
    Peer *peers;
    u8 pad188[0x5C];
    s32 mode;
} Context;

typedef struct {
    u16 type;
    u8 pad02[2];
    Address first;
    Address second;
    u16 firstPort;
    u16 secondPort;
    u16 source;
    u16 selected;
    u16 sequence;
    u16 value;
    u8 pad20[2];
    u8 mode;
    u8 pad23;
} Message; /* 0x24 */

extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern void *libc_memset(void *, s32, u32);
extern s32 net_make_message_header(s32, s32);
extern s32 net_peer_group_get_endpoint_address(s32 *, s32, s32, s32);
extern s32 net_peer_get_address(Context *, s32, s32, Address *, s32 *);

/* Fills the announcement of peer index with both endpoints and their port numbers: the own ones when the peer
 * is the selected one, else those of its record. Returns the error of the lookup that failed. */
s32 net_session_make_peer_info(Context *context, u16 index, Message *out)
{
    Address first;
    Address second;
    u16 selected = 0xFFFE;
    s32 status = 0;
    s32 firstPort;
    s32 secondPort;
    s32 result;
    Peer *peer;

    net_session_find_joined_peer(context, &status, &selected);
    libc_memset(out, 0, sizeof(*out));
    out->type = net_make_message_header(0, sizeof(*out));
    peer = (Peer *)(index * sizeof(Peer) + (u32)context->peers);
    out->source = index;
    out->selected = selected;
    out->sequence = peer->sequence;
    out->value = peer->value;
    out->mode = context->mode;
    if (index == selected) {
        result = net_peer_group_get_endpoint_address((s32 *)context, 0, (s32)&first, (s32)&firstPort);
        if (result) {
            return result;
        }
        result = net_peer_group_get_endpoint_address((s32 *)context, 1, (s32)&second, (s32)&secondPort);
        if (result) {
            return result;
        }
    } else {
        result = net_peer_get_address(context, index, 0, &first, &firstPort);
        if (result) {
            return result;
        }
        result = net_peer_get_address(context, index, 1, &second, &secondPort);
        if (result) {
            return result;
        }
    }
    out->first = first;
    out->second = second;
    out->firstPort = firstPort;
    out->secondPort = secondPort;
    return result;
}
