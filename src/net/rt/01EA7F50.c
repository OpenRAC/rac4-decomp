/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u64 v;
} __attribute__((packed)) U64Pk;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Options;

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
    u8 f4[8];
    U64Pk server;
    u8 packet[0x200];
    s32 size;
    u16 id;
    s32 f21C;
    s32 callback;
} Lookup;

typedef struct {
    u8 pad00[0x50];
    void (*f50)(Address *);
    s32 (*f54)(u64);
} Driver;

extern Driver *rt_socket_api;
extern Lookup rt_pending_dns_query;

extern s32 libc_memset(void *, s32, s32);
extern s32 rt_socket_create(Lookup *, u64, s32, Options *);
extern s32 rt_socket_close(s32);
extern s32 rt_socket_send_to(s32, u64, s32, void *, s32, s32 *);
extern s32 rt_dns_build_question(Lookup *, s8 *);
extern s32 func_01EA88A0(s32);
extern s32 net_clock_get(void *);

/* Starts the lookup of a host name at the given server: one at a time; the answer goes to the query's callback. */
s32 func_01EA7F50(Query *query) {
    Options options;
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
    if (rt_socket_api->f54(query->server.v) != 0) {
        return 2;
    }
    if (rt_pending_dns_query.callback == 0) {
        rt_pending_dns_query.callback = query->callback;
        if (func_01EA88A0(query->name[0]) != 0 || rt_socket_api->f54(query->server.v) != 0) {
            libc_memset(&rt_pending_dns_query, 0, 0x224);
            return 2;
        }
        rt_pending_dns_query.server = query->server;
        libc_memset(&options, 0, 0x10);
        options.f0 = 1;
        options.f4 = 0x200;
        rt_socket_api->f50(&address);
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
        net_clock_get(rt_pending_dns_query.f4);
        rt_pending_dns_query.f21C = 0;
        return 0;
    }
    return 0xC357;
}
