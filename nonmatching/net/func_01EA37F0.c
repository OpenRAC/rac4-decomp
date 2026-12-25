/* Not matching yet: BYTES 37/372 (15 words differ) (tools/try_func.py func_01EA37F0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    void (*f4)(void *);
    s32 f8;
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
    s32 state;
    u8 addr[16];
    u16 port;
} Server;

typedef struct {
    char _p0[0x14];
    s32 f14;
} Owner;

typedef struct {
    char _p0[0x24];
    s32 (*f24)(s32, Request *, s32);
} Driver;

extern s32 D_00167F70;
extern Lock D_001AFD40;
extern Server D_001AFD28;
extern s32 D_001AFD78;
extern Owner *D_00167EFC;
extern Driver *D_00167F40;
extern void func_01EA8C68(void *, u8 *);
extern s32 func_01EA3778(s32 *);
extern void func_01EA5278();

/* Starts the connection to the current server, or runs the caller's callback when a request is already open. */
s32 func_01EA37F0(Src *src, Result *res)
{
    Request req;
    s32 result;

    if (res == 0) {
        return 0x17;
    }
    res->f4 = 0x1E;
    res->f0 = 1;
    if (src == 0) {
        res->f4 = 0x17;
        return 0x17;
    }
    if (src->f0 == 0) {
        res->f4 = 0x26;
        return 0x26;
    }
    if (src->f4 == 0) {
        res->f4 = 0x17;
        return 0x17;
    }
    if (D_00167F70 != 0 && D_001AFD40.f0 != 0 && D_001AFD40.f4 == 0) {
        src->f4(&D_001AFD40);
        res->f4 = 0;
        return 0;
    }
    if (src->f8 == 3) {
        func_01EA3778(&src->f8);
    }
    if (D_001AFD28.state != 3) {
        res->f4 = 0x17;
        return 0x17;
    }
    D_001AFD78 = (s32)src->f4;
    func_01EA8C68(&req, D_001AFD28.addr);
    req.port = D_001AFD28.port;
    req.done = func_01EA5278;
    req.arg = 0;
    result = D_00167F40->f24(D_00167EFC->f14, &req, D_001AFD28.port);
    if (result != 0 && result != 0xD2FE) {
        res->f4 = 0x25;
        return 0x25;
    }
    res->f4 = 0;
    return 0;
}
