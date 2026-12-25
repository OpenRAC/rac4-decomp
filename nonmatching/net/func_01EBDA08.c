/* Not matching yet: SIZE ours 648 / disc 668 (tools/try_func.py func_01EBDA08 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} Config;

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
    char _pC[8];
    s32 f14[6];
    s32 f2C[4];
    s32 f3C[4];
    s32 f4C[5];
    u32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s16 f7C;
    char _p7E[0xA];
    s32 f88;
    char _p8C[0x10];
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    char _pB0[8];
} Pool;

typedef struct {
    char _p0[0x14];
    s32 (*f14)(s32, s32);
} Threads;

extern Threads *D_001681A0;
extern s32 func_01EA9550(void *, u64);
extern s32 func_01EB5FB0(void *, s32, s32);
extern s32 func_01EB6168(void *, void *, s32);
extern s32 func_01EC20E8(Pool *);
extern s32 func_01EA8EC8(s32, s32);
extern s32 func_01EBD750(void);
extern s32 func_01EBD758(s32);
extern s32 func_01EBDCA8(void *);
extern s32 func_01EAB288(void *);

typedef struct { Pool *p; } Handle;
typedef struct { s32 a, b, c, d; } Four;
static inline void defaults(Pool *pool) {
    if (pool->f60 == 0) {
        pool->f60 = 1;
    }
    if (pool->f64 == 0) {
        pool->f64 = 0x1000;
    }
    if (pool->f68 == 0) {
        pool->f68 = 0x1000;
    }
    if (pool->f6C == 0) {
        pool->f6C = 0x5A8;
    }
    if (pool->f70 == 0) {
        pool->f70 = 30;
    }
}
static inline void configure(Pool *pool, Config *config) {
    pool->fA0 = config->f2C;
    pool->f64 = config->fC;
    pool->fA4 = config->f30;
    pool->f68 = config->f10;
    pool->fA8 = config->f34;
    pool->f6C = config->f8;
    pool->fAC = config->f38;
    pool->f70 = config->f14;
    pool->f74 = config->f18;
    pool->f9C = config->f0;
    pool->f88 = config->f24;
    defaults(pool);
}

/* Creates a server from its settings: fills in the defaults, allocates the client table and the queues, and frees everything on failure. */
s32 func_01EBDA08(Pool **out, Config *config) {
    Handle h = { 0 };
    s32 result;

    if (out == 0) {
        return 2;
    }
    *out = 0;
    if (config->f2C == 0 || config->f30 == 0 || config->f34 == 0) {
        return 2;
    }
    result = 0x64;
    func_01EA9550(&h, sizeof(Pool));
    if (h.p == 0) goto fail;
    h.p->f60 = config->f4;
    configure(h.p, config);
    h.p->f78 = func_01EBD758(0x3FF);
    h.p->f7C = func_01EBD758(0xFFFF);
    func_01EA9550(&h.p->f8, h.p->f60 * 0x90);
    if (h.p->f8 == 0) {
        result = 0x64;
        goto fail;
    }
    result = func_01EB5FB0(h.p->f14, config->f1C, 0x40);
    if (result != 0) {
        goto fail;
    }
    result = func_01EB6168(h.p->f2C, h.p->f14, h.p->f68);
    if (result != 0) {
        goto fail;
    }
    if (config->f20 != 0) {
        result = func_01EB6168(h.p->f3C, h.p->f14, h.p->f64);
        if (result != 0) {
            goto fail;
        }
    }
    result = func_01EC20E8(h.p);
    if (result != 0) {
        goto fail;
    }
    if (D_001681A0 != 0) {
        func_01EA8EC8(-1, config->f28);
        D_001681A0->f14(-1, 0);
    } else {
        func_01EA8EC8(-1, 0);
    }
    h.p->f4 = func_01EBD750();
    *out = h.p;
    func_01EAB288(h.p->f4C);
    return result;
fail:
    func_01EBDCA8(h.p);
    return result;
}
