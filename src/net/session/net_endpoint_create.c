/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*Call1)(void);
typedef void (*Call2)(s32);
typedef void (*Call3)(s32, s32);
typedef void (*Call4)(void *);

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
    Call1 f2C;
    Call2 f30;
    Call3 f34;
    Call4 f38;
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
    Call1 fA0;
    Call2 fA4;
    Call3 fA8;
    Call4 fAC;
    char _pB0[8];
} Pool;

typedef struct {
    char _p0[0x14];
    s32 (*f14)(s32, s32);
} Threads;

extern Threads *net_callbacks;
extern s32 dme_heap_calloc(void *, u64);
extern s32 net_pool_create(void *, s32, s32);
extern s32 net_queue_init(void *, void *, s32);
extern s32 net_transport_open(Pool *);
extern s32 dme_set_key(s32, s32);
extern s32 func_01EBD750(void);
extern s32 net_random_nonzero(s32);
extern s32 net_endpoint_destroy(void *);
extern s32 net_clock_read(void *);

/* Takes the settings over into the pool. */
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
}

/* Creates a server from its settings: fills in the defaults, allocates the client table and the queues, and frees everything on failure. */
s32 net_endpoint_create(Pool **out, Config *config) {
    Pool *h = 0;
    s32 result;
    s32 status;

    if (out == 0) {
        return 2;
    }
    *out = 0;
    if (config->f2C == 0) {
        return 2;
    }
    if (config->f30 == 0) {
        return 2;
    }
    if (config->f34 == 0) {
        return 2;
    }
    while (1) {
        dme_heap_calloc(&h, sizeof(Pool));
        if (h == 0) {
            result = 0x64;
            break;
        }
        h->f60 = config->f4;
        configure(h, config);
        if (h->f60 == 0) {
            h->f60 = 1;
        }
        if (h->f64 == 0) {
            h->f64 = 0x1000;
        }
        if (h->f68 == 0) {
            h->f68 = 0x1000;
        }
        if (h->f6C == 0) {
            h->f6C = 0x5A8;
        }
        if (h->f70 == 0) {
            h->f70 = 30;
        }
        h->f78 = net_random_nonzero(0x3FF);
        h->f7C = net_random_nonzero(0xFFFF);
        dme_heap_calloc(&h->f8, h->f60 * 0x90);
        if (h->f8 == 0) {
            result = 0x64;
            break;
        }
        status = net_pool_create(h->f14, config->f1C, 0x40);
        if (status != 0) {
            result = status;
            break;
        }
        status = net_queue_init(h->f2C, h->f14, h->f68);
        if (status != 0) {
            result = status;
            break;
        }
        if (config->f20 != 0) {
            status = net_queue_init(h->f3C, h->f14, h->f64);
            if (status != 0) {
                result = status;
                break;
            }
        }
        result = net_transport_open(h);
        if (result != 0) {
            break;
        }
        if (net_callbacks != 0) {
            dme_set_key(-1, config->f28);
            net_callbacks->f14(-1, 0);
        } else {
            dme_set_key(-1, 0);
        }
        h->f4 = func_01EBD750();
        *out = h;
        net_clock_read(h->f4C);
        return result;
    }
    net_endpoint_destroy(h);
    return result;
}
