/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_0014E8E0 and func_0014E958.
 * The caller only matches when both address helpers are compiled in the same file. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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
extern PeerState *dme_runtime_pal;
extern s32 dme_peer_transport_initialized;
extern ServerAddress dme_current_server;
extern AddressResult dme_resolved_endpoints_full;
extern AddressCallback dme_address_callback_full;
extern void dme_on_address_resolved();
extern AddressApi *rt_socket_api_ntsc[];
extern void *libc_memcpy(void *, const void *, u32);

s32 dme_set_current_server(ServerAddress *address) {
    if (!address) {
        return 23;
    }
    libc_memcpy(&dme_current_server, address, sizeof(*address));
    return 0;
}

s32 func_01EA8C68__pal(NetAddress *out, const char *text) {
    return rt_socket_api_ntsc[0]->fromText(out, text);
}

/* Starts (or reuses) the lookup of this console's public address; the answer goes to options->callback. */
s32 dme_resolve_server_address(AddressOptions *options, AddressResult *result) {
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
    if (dme_peer_transport_initialized && dme_resolved_endpoints_full.version && !dme_resolved_endpoints_full.status) {
        options->callback(&dme_resolved_endpoints_full);
    } else {
        if (options->address.type == 3) {
            dme_set_current_server(&options->address);
        }
        if (dme_current_server.type != 3) {
            result->status = 23;
            return 23;
        }
        dme_address_callback_full = options->callback;
        func_01EA8C68__pal(&endpoint.address, dme_current_server.address);
        endpoint.port = dme_current_server.port;
        endpoint.reply = dme_on_address_resolved;
        endpoint.context = 0;
        status = D_00167FC0->resolve(dme_runtime_pal->handle, &endpoint);
        if (status != 0 && status != 0xD2FE) {
            result->status = 37;
            return 37;
        }
    }
    result->status = 0;
    return 0;
}
