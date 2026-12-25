/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00160740. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u32 seconds;
    u32 microseconds;
} DmeTime;

typedef struct DmeItem DmeItem;

typedef struct {
    u32 flags;
    s32 capacity;
    s32 field08;
} SocketOptions;

struct DmeItem {
    s32 field00;
    s32 field04;
    s32 index;
    SocketOptions options;
    u32 flags;
    s32 cached;
};

typedef struct {
    s32 words[2];
} NetAddress;

typedef struct {
    u8 pad00[0x50];
    void (*clear)(NetAddress *address);
    u8 pad54[4];
    s32 (*equal)(NetAddress a, NetAddress b);
} NetApi;

typedef NetAddress QueryAddress;
typedef struct { QueryAddress addresses[16]; u32 count; s32 status; } QueryResponse;

typedef struct {
    DmeItem *handle;
    DmeTime timer;
    NetAddress destination;
    u8 payload[0x200];
    u32 length;
    u16 id;
    u8 pad216[2];
    u32 attempts;
    void (*callback)(QueryResponse *);
} PendingQuery;

extern NetApi *rt_socket_api;
extern u8 D_001B1F40[0x200];
extern QueryResponse D_001B2140;
s32 rt_dns_read_header(PendingQuery *, u8 *, u32, u32 *, u32 *);
s32 rt_dns_read_answer(PendingQuery *, u8 *, u32, u32 *, QueryAddress *, u32 *);
extern void *libc_memset(void *, s32, u32);
extern void rt_socket_close(DmeItem *);
extern s32 rt_socket_receive_from(DmeItem *, NetAddress *, s32 *, void *, u32, u32 *);

/* Checks the pending DNS query's socket for a reply from its server, delivers the addresses or
   an error to the callback and closes the finished query. Returns 0. */
s32 rt_dns_poll_reply(void *state) {
    PendingQuery *query = state;
    NetAddress address;
    s32 port;
    u32 received = 0;
    u32 pos = 0;
    u32 answers = 0;
    s32 result;
    u32 i;

    if (query->callback != 0) {
        rt_socket_api->clear(&address);
        port = 0;
        rt_socket_receive_from(query->handle, &address, &port, D_001B1F40, sizeof(D_001B1F40), &received);
        if (received != 0) {
            libc_memset(&D_001B2140, 0, sizeof(D_001B2140));
            if (!rt_socket_api->equal(address, query->destination)) {
                return 0;
            }
            if (port != 0x35) {
                return 0;
            }
            if (received < 12) {
                return 0;
            }
            result = rt_dns_read_header(query, D_001B1F40, received, &pos, &answers);
            if (result != 0) {
                D_001B2140.status = result;
                query->callback(&D_001B2140);
                rt_socket_close(query->handle);
                libc_memset(query, 0, sizeof(*query));
                return 0;
            }
            for (i = 0; i < answers; i++) {
                result = rt_dns_read_answer(query, D_001B1F40, received, &pos,
                                       &D_001B2140.addresses[D_001B2140.count], &D_001B2140.count);
                if (result != 0) {
                    D_001B2140.status = result;
                    query->callback(&D_001B2140);
                    rt_socket_close(query->handle);
                    libc_memset(query, 0, sizeof(*query));
                    return 0;
                }
            }
            D_001B2140.status = result;
            query->callback(&D_001B2140);
            rt_socket_close(query->handle);
            libc_memset(query, 0, sizeof(*query));
        }
    }
    return 0;
}
