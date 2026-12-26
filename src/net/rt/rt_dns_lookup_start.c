/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u64 v;
} __attribute__((packed)) U64Pk;

typedef struct {
    s32 kind;
    s32 f4;
    s32 f8;
    s32 fC;
} RtSocketOptions;

typedef struct {
    u64 v;
    u64 f8;
} Address;

typedef struct {
    s8 name[0x100];
    U64Pk server;
    s32 callback;
} Query;

typedef struct {
    s32 socket;
    u8 send_time[8];
    U64Pk server;
    u8 packet[0x200];
    s32 size;
    u16 id;
    s32 retry_count;
    s32 callback;
} DnsPendingQuery;

typedef struct {
    u8 pad00[0x50];
    void (*address_clear)(Address *);
    s32 (*address_is_empty)(u64);
} RtSocketApi;

extern RtSocketApi *rt_socket_api;
extern DnsPendingQuery rt_pending_dns_query;

extern s32 libc_memset(void *, s32, s32);
extern s32 rt_socket_create(DnsPendingQuery *, u64, s32, RtSocketOptions *);
extern s32 rt_socket_close(s32);
extern s32 rt_socket_send_to(s32, u64, s32, void *, s32, s32 *);
extern s32 rt_dns_build_question(DnsPendingQuery *, s8 *);
extern s32 rt_dns_is_digit(s32);
extern s32 net_clock_get(void *);

/* Starts the lookup of a host name at the given server: one at a time; the answer goes to the query's callback. */
s32 rt_dns_lookup_start(Query *query) {
    RtSocketOptions options;
    Address address;
    s32 sent = 0;
    s32 result;

    if (query == 0) {
        return 2;
    }
    if (query->callback == 0) {
        return 2;
    }
    if (query->name[0] == 0) {
        return 2;
    }
    if (rt_socket_api->address_is_empty(query->server.v) != 0) {
        return 2;
    }
    if (rt_pending_dns_query.callback == 0) {
        rt_pending_dns_query.callback = query->callback;
        if (rt_dns_is_digit(query->name[0]) != 0 || rt_socket_api->address_is_empty(query->server.v) != 0) {
            libc_memset(&rt_pending_dns_query, 0, 0x224);
            return 2;
        }
        rt_pending_dns_query.server = query->server;
        libc_memset(&options, 0, 0x10);
        options.kind = 1;
        options.f4 = 0x200;
        rt_socket_api->address_clear(&address);
        result = rt_socket_create(&rt_pending_dns_query, address.v, 0, &options);
        if (result != 0) {
            libc_memset(&rt_pending_dns_query, 0, 0x224);
            return result;
        }
        rt_dns_build_question(&rt_pending_dns_query, query->name);
        result = rt_socket_send_to(rt_pending_dns_query.socket, rt_pending_dns_query.server.v, 0x35, rt_pending_dns_query.packet, rt_pending_dns_query.size, &sent);
        if (result != 0) {
            rt_socket_close(rt_pending_dns_query.socket);
            libc_memset(&rt_pending_dns_query, 0, 0x224);
            return result;
        }
        net_clock_get(rt_pending_dns_query.send_time);
        rt_pending_dns_query.retry_count = 0;
        return 0;
    }
    return 0xC357;
}
