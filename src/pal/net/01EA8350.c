/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00160740. */
#include "common.h"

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

extern NetApi *D_00167FB4;
extern u8 D_001B1F40[0x200];
extern QueryResponse D_001B2140;
s32 func_01EA8518(PendingQuery *, u8 *, u32, u32 *, u32 *);
s32 func_01EA8720(PendingQuery *, u8 *, u32, u32 *, QueryAddress *, u32 *);
extern void *func_0011A518(void *, s32, u32);
extern void func_01EA76E8(DmeItem *);
extern s32 func_01EA7BC8(DmeItem *, NetAddress *, s32 *, void *, u32, u32 *);

s32 func_01EA8350__pal(void *state) {
    PendingQuery *query = state;
    NetAddress address;
    s32 port;
    u32 received = 0;
    u32 pos = 0;
    u32 answers = 0;
    s32 result;
    u32 i;

    if (query->callback != 0) {
        D_00167FB4->clear(&address);
        port = 0;
        func_01EA7BC8(query->handle, &address, &port, D_001B1F40, sizeof(D_001B1F40), &received);
        if (received != 0) {
            func_0011A518(&D_001B2140, 0, sizeof(D_001B2140));
            if (!D_00167FB4->equal(address, query->destination)) {
                return 0;
            }
            if (port != 0x35) {
                return 0;
            }
            if (received < 12) {
                return 0;
            }
            result = func_01EA8518(query, D_001B1F40, received, &pos, &answers);
            if (result != 0) {
                D_001B2140.status = result;
                query->callback(&D_001B2140);
                func_01EA76E8(query->handle);
                func_0011A518(query, 0, sizeof(*query));
                return 0;
            }
            for (i = 0; i < answers; i++) {
                result = func_01EA8720(query, D_001B1F40, received, &pos,
                                       &D_001B2140.addresses[D_001B2140.count], &D_001B2140.count);
                if (result != 0) {
                    D_001B2140.status = result;
                    query->callback(&D_001B2140);
                    func_01EA76E8(query->handle);
                    func_0011A518(query, 0, sizeof(*query));
                    return 0;
                }
            }
            D_001B2140.status = result;
            query->callback(&D_001B2140);
            func_01EA76E8(query->handle);
            func_0011A518(query, 0, sizeof(*query));
        }
    }
    return 0;
}
