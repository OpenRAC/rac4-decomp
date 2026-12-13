/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 2/424 (2 words differ).
 * First differing words at +0x64, +0x68.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EA7F50 nonmatching/pal/net/func_01EA7F50.c --diff
 */
#include "common.h"
typedef struct __attribute__((packed)) {
    s64 value;
} Addr;
typedef struct {
    s32 type, size, reserved[2];
} Options;
typedef struct {
    s8 name[256];
    Addr addr;
    void *cb;
} Request;
typedef struct {
    void *handle;
    u8 timer[8];
    Addr addr;
    u8 data[512];
    s32 length, id, state;
    void *cb;
} Query;
typedef struct {
    u8 pad[80];
    void (*init)(Addr *);
    s32 (*check)(Addr);
} Ops;
extern Ops *D_00167FB4[];
extern Query D_001B2208;
extern s32 func_01EA88A0(s32);
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA75F8(void **, Addr, s32, Options *);
extern s32 func_01EA80F8(Query *, s8 *);
extern s32 func_01EA7830(u8 *, Addr, s32, s32, s32, s32 *);
extern void func_01EA76E8(void *);
extern s32 func_01EAB270(void *);
s32 func_01EA7F50(Request *req) {
    Options opts;
    Addr local __attribute__((aligned(16)));
    s32 count __attribute__((aligned(16))) = 0;
    s32 status;
    Query *q;
    if (!req)
        return 2;
    if (!req->cb)
        return 2;
    if (!req->name[0])
        return 2;
    if (D_00167FB4[0]->check(req->addr))
        return 2;
    q = &D_001B2208;
    if (q->cb)
        return 0xc357;
    q->cb = req->cb;
    if (func_01EA88A0(req->name[0]) || D_00167FB4[0]->check(req->addr)) {
        func_0011A518(q, 0, sizeof(*q));
        return 2;
    }
    q->addr = req->addr;
    func_0011A518(&opts, 0, 16);
    opts.type = 1;
    opts.size = 512;
    D_00167FB4[0]->init(&local);
    status = func_01EA75F8(&q->handle, local, 0, &opts);
    if (status) {
        func_0011A518(q, 0, sizeof(*q));
        return status;
    }
    func_01EA80F8(q, req->name);
    status = func_01EA7830(q->handle, q->addr, 53, (s32)q->data, q->length, &count);
    if (status) {
        func_01EA76E8(q->handle);
        func_0011A518(q, 0, sizeof(*q));
        return status;
    }
    func_01EAB270(q->timer);
    q->state = 0;
    return 0;
}
