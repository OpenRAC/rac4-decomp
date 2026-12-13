/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 11/372 (7 words differ).
 * First differing words at +0xA8, +0xFC, +0x104, +0x10C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EA37F0__pal nonmatching/pal/net/func_01EA37F0.c --diff
 */
#include "common.h"
typedef struct {
    s32 kind;
    u8 addr[16];
    u16 port, pad;
} Source;
typedef void (*Callback)(void *);
typedef struct {
    int valid;
    Callback cb;
    Source source;
} Input;
typedef struct {
    s32 state, status;
} Reply;
typedef struct {
    u8 hdr[8];
    s32 port;
    Callback cb;
    int arg;
} Request;
typedef struct {
    u8 pad[0x24];
    int (*start)(s32, Request *);
} Ops;
typedef struct {
    u8 pad[0x14];
    s32 handle;
} Context;
extern s32 func_01EA3778(s32);
extern s32 func_01EA8C68(void *, const void *);
extern void func_01EA5278(void *);
extern Context *D_00167F7C;
extern Ops *D_00167FC0;
extern s32 D_00167FF0;
extern s32 D_001AFDC0[];
extern Source D_001AFDA8;
extern Callback D_001AFDF8;
s32 func_01EA37F0__pal(Input *in, Reply *out) {
    Request req;
    int status;
    Ops *ops;
    int handle;
    if (!out)
        return 23;
    out->status = 30;
    out->state = 1;
    if (!in) {
        out->status = 23;
        return 23;
    }
    if (!in->valid) {
        out->status = 38;
        return 38;
    }
    if (!in->cb)
        goto invalid;
    if (D_00167FF0 && D_001AFDC0[0] && !D_001AFDC0[1]) {
        in->cb(D_001AFDC0);
        out->status = 0;
        return 0;
    }
    if (in->source.kind == 3)
        func_01EA3778((s32)&in->source);
    if (D_001AFDA8.kind != 3) {
    invalid:
        out->status = 23;
        return 23;
    }
    D_001AFDF8 = in->cb;
    func_01EA8C68(req.hdr, D_001AFDA8.addr);
    handle = D_00167F7C->handle;
    ops = D_00167FC0;
    req.cb = func_01EA5278;
    req.port = D_001AFDA8.port;
    req.arg = 0;
    status = ops->start(handle, &req);
    if (status && status != 0xd2fe) {
        out->status = 37;
        return 37;
    }
    out->status = 0;
    return 0;
}
