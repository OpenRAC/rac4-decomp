/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 state;
    u8 addr[16];
    u16 port;
} Server;

typedef struct {
    s32 version;
    void (*on_resolved)(void *);
    Server server;
} Src;

typedef struct {
    s32 f0;
    s32 error_code;
} Result;

typedef struct {
    s32 f0;
    s32 f4;
} Lock;

typedef struct {
    u8 addr[8];
    s32 port;
    void (*done)();
    s32 arg;
} Request;

typedef struct {
    u8 pad0[0x14];
    void *driver_handle;
} Owner;

typedef struct {
    u8 pad0[0x24];
    s32 (*f24)(void *, Request *);
} Driver;

extern s32 dme_peer_transport_initialized;
extern Lock dme_resolved_endpoints_full;
extern Server dme_current_server;
extern s32 dme_address_callback_full;
extern Owner *dme_runtime;
extern Driver *D_00167F40;
extern s32 rt_address_parse(void *, u8 *);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern void dme_on_address_resolved();

/* Makes a server the current one: 0, or 0x17 without one. */
s32 dme_set_current_server(Server *server) {
    s32 error = 0x17;

    if (server != 0) {
        libc_memcpy(&dme_current_server, server, sizeof(Server));
        error = 0;
    }
    return error;
}

/* Clears a record of 0x20 bytes and marks it as in use: 0, or 0x17 without one. */
s32 dme_init_server_record(s32 *record) {
    s32 error = 0x17;

    if (record != 0) {
        libc_memset(record, 0, 0x20);
        record[0] = 1;
        error = 0;
    }
    return error;
}

/* Starts the connection to the current server, or runs the caller's callback when a request is already open. */
s32 dme_resolve_server_address(Src *src, Result *res) {
    Request req;
    s32 result;

    if (res == 0) {
        return 0x17;
    }
    res->error_code = 0x1E;
    res->f0 = 1;
    if (src == 0) {
        goto invalid;
    }
    if (src->version == 0) {
        res->error_code = 0x26;
        return 0x26;
    }
    if (src->on_resolved == 0) {
        goto invalid;
    }
    if (dme_peer_transport_initialized != 0 && dme_resolved_endpoints_full.f0 != 0 && dme_resolved_endpoints_full.f4 == 0) {
        src->on_resolved(&dme_resolved_endpoints_full);
        res->error_code = 0;
        return 0;
    }
    if (src->server.state == 3) {
        dme_set_current_server(&src->server);
    }
    if (dme_current_server.state != 3) {
invalid:
        res->error_code = 0x17;
        return 0x17;
    }
    dme_address_callback_full = (s32)src->on_resolved;
    rt_address_parse(&req, dme_current_server.addr);
    req.port = dme_current_server.port;
    req.done = dme_on_address_resolved;
    req.arg = 0;
    result = D_00167F40->f24(dme_runtime->driver_handle, &req);
    if (result != 0 && result != 0xD2FE) {
        res->error_code = 0x25;
        return 0x25;
    }
    res->error_code = 0;
    return 0;
}
