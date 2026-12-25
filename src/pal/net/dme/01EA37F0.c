/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0014E8E0 and func_0014E958.
 * The caller only matches when both address helpers are compiled in the same file. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    s32 words[2];
} NetAddress;

typedef struct {
    NetAddress address;
    s32 port;
    void (*reply)();
    s32 context;
} PeerEndpoint;

typedef struct {
    u8 pad00[0x24];
    s32 (*resolve)(void *handle, PeerEndpoint *endpoint);
} PeerApi;

typedef struct {
    u8 pad00[0x14];
    void *handle;
} PeerState;

typedef struct {
    s32 type;
    char address[16];
    u16 port;
    u8 pad16[2];
} ServerAddress;

typedef struct {
    s32 version;
    s32 status;
} AddressResult;

typedef s32 (*AddressCallback)(AddressResult *result);

typedef struct {
    s32 version;
    AddressCallback callback;
    ServerAddress address;
} AddressOptions;

typedef struct {
    u8 pad00[0x64];
    s32 (*fromText)(NetAddress *out, const char *text);
} AddressApi;

extern PeerApi *D_00167FC0;
extern PeerState *D_00167F7C;
extern s32 D_00167FF0;
extern ServerAddress D_001AFDA8;
extern AddressResult D_001AFDC0;
extern AddressCallback D_001AFDF8;
extern void dme_on_address_resolved();
extern AddressApi *D_00167F34[];
extern void *libc_memcpy(void *, const void *, u32);

s32 func_01EA3778__pal(ServerAddress *address) {
    if (!address) {
        return 23;
    }
    libc_memcpy(&D_001AFDA8, address, sizeof(*address));
    return 0;
}

s32 func_01EA8C68__pal(NetAddress *out, const char *text) {
    return D_00167F34[0]->fromText(out, text);
}

/* Starts (or reuses) the lookup of this console's public address; the answer goes to options->callback. */
s32 func_01EA37F0__pal(AddressOptions *options, AddressResult *result) {
    PeerEndpoint endpoint;
    s32 status;

    if (!result) {
        return 23;
    }
    result->status = 30;
    result->version = 1;
    if (!options) {
        result->status = 23;
        return 23;
    }
    if (!options->version) {
        result->status = 38;
        return 38;
    }
    if (!options->callback) {
        result->status = 23;
        return 23;
    }
    if (D_00167FF0 && D_001AFDC0.version && !D_001AFDC0.status) {
        options->callback(&D_001AFDC0);
    } else {
        if (options->address.type == 3) {
            func_01EA3778__pal(&options->address);
        }
        if (D_001AFDA8.type != 3) {
            result->status = 23;
            return 23;
        }
        D_001AFDF8 = options->callback;
        func_01EA8C68__pal(&endpoint.address, D_001AFDA8.address);
        endpoint.port = D_001AFDA8.port;
        endpoint.reply = dme_on_address_resolved;
        endpoint.context = 0;
        status = D_00167FC0->resolve(D_00167F7C->handle, &endpoint);
        if (status != 0 && status != 0xD2FE) {
            result->status = 37;
            return 37;
        }
    }
    result->status = 0;
    return 0;
}
