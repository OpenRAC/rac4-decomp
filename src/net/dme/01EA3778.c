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
    s32 f0;
    void (*f4)(void *);
    Server server;
} Src;

typedef struct {
    s32 f0;
    s32 f4;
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
    void *f14;
} Owner;

typedef struct {
    u8 pad0[0x24];
    s32 (*f24)(void *, Request *);
} Driver;

extern s32 D_00167F70;
extern Lock D_001AFD40;
extern Server D_001AFD28;
extern s32 D_001AFD78;
extern Owner *dme_runtime;
extern Driver *D_00167F40;
extern s32 func_01EA8C68(void *, u8 *);
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern void dme_on_address_resolved();

/* Makes a server the current one: 0, or 0x17 without one. */
s32 func_01EA3778(Server *server) {
    s32 error = 0x17;

    if (server != 0) {
        libc_memcpy(&D_001AFD28, server, sizeof(Server));
        error = 0;
    }
    return error;
}

/* Clears a record of 0x20 bytes and marks it as in use: 0, or 0x17 without one. */
s32 func_01EA37B0(s32 *record) {
    s32 error = 0x17;

    if (record != 0) {
        libc_memset(record, 0, 0x20);
        record[0] = 1;
        error = 0;
    }
    return error;
}

/* Starts the connection to the current server, or runs the caller's callback when a request is already open. */
s32 func_01EA37F0(Src *src, Result *res) {
    Request req;
    s32 result;

    if (res == 0) {
        return 0x17;
    }
    res->f4 = 0x1E;
    res->f0 = 1;
    if (src == 0) {
        goto invalid;
    }
    if (src->f0 == 0) {
        res->f4 = 0x26;
        return 0x26;
    }
    if (src->f4 == 0) {
        goto invalid;
    }
    if (D_00167F70 != 0 && D_001AFD40.f0 != 0 && D_001AFD40.f4 == 0) {
        src->f4(&D_001AFD40);
        res->f4 = 0;
        return 0;
    }
    if (src->server.state == 3) {
        func_01EA3778(&src->server);
    }
    if (D_001AFD28.state != 3) {
invalid:
        res->f4 = 0x17;
        return 0x17;
    }
    D_001AFD78 = (s32)src->f4;
    func_01EA8C68(&req, D_001AFD28.addr);
    req.port = D_001AFD28.port;
    req.done = dme_on_address_resolved;
    req.arg = 0;
    result = D_00167F40->f24(dme_runtime->f14, &req);
    if (result != 0 && result != 0xD2FE) {
        res->f4 = 0x25;
        return 0x25;
    }
    res->f4 = 0;
    return 0;
}
