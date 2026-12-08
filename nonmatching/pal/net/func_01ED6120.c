/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. SIZE ours 248 / disc 244.
 *
 * The canonical 01E9E8C8 provider takes one s32 address word. PAL also assigns registers a1-a3 around the call, whose independent formal uses are not established by that provider.
 * Global address scheduling differs. Refer to the stock and temporary binding audits separately.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ED6120__pal nonmatching/pal/net/func_01ED6120.c --diff
 */
#include "common.h"

typedef struct {
    s32 handle;
    s32 op;
    void (*callback)(void *);
    s32 *out;
} Request;

extern s32 func_01E9E630(s32 *);
extern s32 func_01E9E798(void);
extern s32 func_01E9E8C8(s32);
extern s32 func_01ED5778(void);
extern void func_01ED5FD8(void *);

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s32 D_00169D28;
extern s32 D_00169D2C;
extern s32 D_00169D30;
extern s32 D_21D990;

s32 func_01ED6120__pal(void)
{
    Request req;
    s32 initial = 0;
    s32 out;
    s32 status;
    s32 sendResult;
    s32 expected;
    s32 op;
    s32 *opState;
    s32 *doneFlags;
    s32 *pendingFlags;

    func_01E9E630(&initial);
    expected = D_00169CD0;
    if (expected != 1)
        return -15;
    status = func_01ED5778();
    if (status != 0)
        return status;

    sendResult = func_01E9E798();
    opState = &D_00169D2C;
    doneFlags = &D_21D990;
    pendingFlags = &D_00169D28;
    op = *opState;
    if (op == expected && *doneFlags == *pendingFlags) {
        *opState = 0;
        *doneFlags = 0;
        *pendingFlags = 0;
        req.handle = D_00169CD4;
        req.op = op;
        req.callback = func_01ED5FD8;
        req.out = &out;
        out = 0;
        func_01E9E8C8((s32)&req);
        D_00169CD4 = 0;
        return sendResult == 0 ? 0 : -3;
    }
    if (sendResult != 0) {
        D_00169D30 = sendResult;
        return -10;
    }
    return 0;
}
