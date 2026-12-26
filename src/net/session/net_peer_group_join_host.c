/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 status;
    void *first;
    void *second;
    u8 pad0C[0x18];
    u16 token;
} Slot;

typedef struct {
    void *transport;
    u8 pad04[0x180];
    Slot *slot;
    u8 pad188[0x1A];
    u16 target;
    u8 pad1A4[0x2C];
    u32 option1;
    u32 option2;
    u8 pad1D8[0x18];
    void *context;
} Conn;

typedef struct {
    NetAddressWords first;
    NetAddressWords second;
    s32 firstId;
    s32 secondId;
    u16 token;
} Target;

/* A token as a number or as the bytes that are sent. */
typedef union {
    u16 number;
    u8 bytes[2];
} Token;

typedef struct {
    NetAddressWords address;
    s32 id;
    s32 index;
    u16 key;
    s32 option1;
    s32 option2;
    void (*onFirst)(void *, void *, u32, s32, void **);
    void (*onSecond)(s32, s32, u8 *, s32, s32, s32, s32 *);
    void *owner;
} Request;

extern void *libc_memset(void *, s32, u32);
extern void rt_address_clear(void *);
extern s32 rt_addresses_equal(NetAddressWords, NetAddressWords);
extern void net_session_on_link_event(void *, void *, u32, s32, void **);
extern void net_session_dispatch_bundle(s32, s32, u8 *, s32, s32, s32, s32 *);
extern void net_session_find_joined_peer(void *, s32 *, u16 *);
extern void net_session_clear_peer(void *, void *);
extern s32 net_endpoint_open_connection(void *, void *, void **);

/* Start a connection to a target through each of its two addresses that is set. */
s32 net_peer_group_join_host(Conn *c, Target *target, void *context)
{
    Request one, two;
    u16 index = 0xFFFE;
    s32 status = 0;
    Slot *slot;
    s32 error;

    if (c == NULL)
        return 2;
    net_session_find_joined_peer(c, &status, &index);
    if (status == 0) {
        slot = c->slot;
        net_session_clear_peer(c, slot);
        if (rt_addresses_equal(target->first, target->second) && target->firstId == target->secondId) {
            rt_address_clear(&target->first);
            target->firstId = 0;
        }
        if (!rt_address_is_empty(target->second) && target->secondId) {
            void *handle;

            libc_memset(&two, 0, sizeof(two));
            two.address = target->second;
            handle = slot->second;
            two.id = target->secondId;
            two.index = 0;
            two.key = ((Token *)&target->token)->number;
            two.option1 = c->option1;
            two.option2 = c->option2;
            two.onFirst = net_session_on_link_event;
            two.onSecond = net_session_dispatch_bundle;
            two.owner = c;
            if (handle)
                return 0xD2F3;
            error = net_endpoint_open_connection(c->transport, &two, &slot->second);
            if (error)
                return error;
            {
                u16 token = target->token;

                c->target = 0;
                slot->status = 1;
                slot->token = token;
            }
        }
        if (!rt_address_is_empty(target->first) && target->firstId) {
            void *handle;

            libc_memset(&one, 0, sizeof(one));
            one.address = target->first;
            one.id = target->firstId;
            one.index = 0;
            one.key = ((Token *)&target->token)->number;
            one.option1 = c->option1;
            one.option2 = c->option2;
            handle = slot->first;
            one.onFirst = net_session_on_link_event;
            one.onSecond = net_session_dispatch_bundle;
            one.owner = c;
            if (handle)
                return 0xD2F3;
            error = net_endpoint_open_connection(c->transport, &one, &slot->first);
            if (error)
                return error;
            {
                u16 token = target->token;

                c->target = 0;
                slot->status = 1;
                slot->token = token;
            }
        }
        if (slot->status != 1)
            return 0xD4ED;
        c->context = context;
        return 0;
    }
    return 0xD4E7;
}
