/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/net_peers.h"
#include "net_configured_address.h"
#include "names/net.h"

typedef struct {
    s32 status;
    PalNetTransportPeer *first, *second;
    u8 pad0C[0x18];
    u16 token;
    u8 pad26[0xE];
    u16 order;
    u8 pad36[0x16];
    s32 local;
} Slot;

typedef struct {
    void *transport;
    u8 pad04[0x180];
    Slot *peers;
    u8 pad188[0x14];
    u16 count;
    u8 pad19E[4];
    u16 target, selected;
    u8 pad1A6[0x2A];
    u32 option1, option2;
    u8 pad1D8[8];
    u16 maxOrder;
    u8 pad1E2[2];
    s32 flag;
} Conn;

typedef struct {
    NetAddressWords first __attribute__((packed));
    NetAddressWords second __attribute__((packed));
    s32 firstId, secondId;
    u16 token;
} Entry;

/* A token as a number or as the bytes that are sent. */
typedef union {
    u16 number;
    u8 bytes[2];
} Token;

typedef struct {
    NetAddressWords address;
    s32 id, index;
    u16 key;
    u32 option1, option2;
    void (*onFirst)(void *, void *, u32, s32, void **);
    void (*onSecond)(s32, s32, u8 *, s32, s32, s32, s32 *);
    Conn *owner;
} Request;

extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern void net_connection_set_user_data(s32 *, s32);
extern void net_session_on_link_event(void *, void *, u32, s32, void **);
extern void net_session_dispatch_bundle(s32, s32, u8 *, s32, s32, s32, s32 *);
extern s32 net_session_take_pending_link(Conn *, Request *, PalNetTransportPeer **);
extern s32 net_connection_accept(s32, s32 *);
extern s32 net_endpoint_connect(void *, Request *, PalNetTransportPeer **);

extern s32 net_session_find_peer_by_address(void *, void *, u16 *);
extern s32 net_session_claim_free_peer(Conn *);
extern s32 rt_addresses_equal(NetAddressWords, NetAddressWords);
extern void rt_address_clear(void *);
extern s32 func_01EBCF88(void *, void *);

/* Adds a peer to a session: finds a free slot for it and opens a connection to each of its two addresses. */
s32 net_peer_group_add_peer(Conn *c, Entry *entry)
{
    Request req;
    u16 index;
    s32 status;
    Slot *slot;
    s32 error;
    s32 next;

    status = 0;
    index = 0xFFFE;
    if (c == NULL)
        return 2;
    if (rt_address_is_empty(entry->first))
        return 2;
    if (rt_address_is_empty(entry->second))
        return 2;
    net_session_find_joined_peer(c, &status, &index);
    if (status == 9) {
    index = -2;
    error = net_session_find_peer_by_address(c, entry, &index);
    if (error)
        return error;
    if (index == 0xFFFE) {
    next = net_session_claim_free_peer(c);
    index = next;
    if (next == 0xFFFE)
        return 0xD4E8;
    req.index = index;
    slot = &c->peers[index];
    slot->order = 0;
    if (rt_addresses_equal(entry->first, entry->second) && entry->firstId == entry->secondId) {
        rt_address_clear(entry);
        entry->firstId = 0;
    }
    req.index = index;
    req.key = ((Token *)&entry->token)->number;
    req.onSecond = net_session_dispatch_bundle;
    req.onFirst = net_session_on_link_event;
    req.option1 = c->option1;
    req.option2 = c->option2;
    req.owner = c;
    if (!rt_address_is_empty(entry->first) && entry->firstId) {
        req.address = entry->first;
        req.id = entry->firstId;
        error = net_session_take_pending_link(c, &req, &slot->first);
        if (error)
            return error;
        if (slot->first) {
            net_connection_set_user_data((s32 *)slot->first, index);
            net_connection_accept((s32)c->transport, (s32 *)slot->first);
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->first);
        } else {
            error = net_endpoint_connect(c->transport, &req, &slot->first);
            if (error)
                return error;
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->first);
        }
    }
    if (!rt_address_is_empty(entry->second) && entry->secondId) {
        req.address = entry->second;
        req.id = entry->secondId;
        error = net_session_take_pending_link(c, &req, &slot->second);
        if (error)
            return error;
        if (slot->second) {
            net_connection_set_user_data((s32 *)slot->second, index);
            net_connection_accept((s32)c->transport, (s32 *)slot->second);
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->second);
        } else {
            error = net_endpoint_connect(c->transport, &req, &slot->second);
            if (error)
                return error;
            slot->status = 2;
            slot->token = entry->token;
            func_01EBCF88(c, slot->second);
        }
    }
    } else {
        return 0xD4E7;
    }
    }
    return 0;
}
