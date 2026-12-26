/* cflags: @ee32-040921 @eeas -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { s32 f0; s32 f4; } Type1;

/* Which sides a session has. */
typedef enum { MODE_0, MODE_1, MODE_2 } Mode1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} __attribute__((aligned(16))) Type2;

typedef struct {
    Mode1 f0;
    Type1 f4;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    void *f2C;
    u32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
} Type3;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    void *socket;
    s32 f20[2];
    s32 f28[2];
    s32 f30;
    s32 f34[2];
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48[3];
    s32 f54[6];
    s32 f6C[9];
    s32 f90;
    s32 f94;
} Type4;

typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    Type3 fC;
    s32 f64[7];
    Type1 f80;
    s32 f88[3];
    Type4 *f94[2];
    Type4 *f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
} Type5;

typedef struct {
    s32 f0[5];
    s32 (*f14)(s32, s32);
    s32 (*f18)(s32, s32, s32);
    s32 f1C[16];
    void (*f5C)(s32);
} Type6;

extern s32 net_session_count;
extern Type6 *net_callbacks;
extern void *libc_memcpy(void *, const void *, u32);
extern s32 dme_ring_reset(void *);
extern s32 rt_socket_create(void **, Type1, s32, Type2 *);
extern void rt_address_clear(Type1 *);
extern s32 dme_heap_calloc(void **, u64);
extern s32 net_clock_get(void *);
extern s32 net_session_check_connected(Type5 *);
extern s32 net_session_allocate(s32 *, Mode1, s32, s32);
extern Type5 *net_session_get(u32);

/* Stores the callbacks of a session and the value they get. */
static __inline__ void set_callbacks(Type5 *session, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    session->fA4 = a;
    session->fA8 = b;
    session->fAC = c;
    session->fB8 = d;
    session->fB0 = e;
    session->fB4 = f;
    session->fA0 = g;
    session->fBC = h;
}

/* Opens a session as its settings say: makes the record, copies the settings and callbacks into it, resets its two
   connections and connects the one that this side needs. Returns 0 or an error code. */
s32 net_session_open(s32 *id_out, Type3 *settings) {
    Type2 options;
    Type1 any;
    s32 id = 0;
    s32 result;
    Type5 *session;
    Type4 *link;
    u32 i;
    Mode1 mode;

    if (settings->fC == 0) {
        return 2;
    }
    if (settings->f3C == 0) {
        return 2;
    }
    if (settings->f0 >= MODE_2) {
        return 2;
    }
    rt_address_clear(&any);
    mode = settings->f0;
    *id_out = net_session_count + 1;
    result = net_session_allocate(&id, mode, settings->f24, settings->f28);
    if (result != 0) {
        return result;
    }
    *id_out = id;
    if (net_callbacks != 0) {
        net_callbacks->f5C(id & 0x7FFFFFFF);
        net_callbacks->f14(id & 0x7FFFFFFF, 0);
        net_callbacks->f18(id & 0x7FFFFFFF, 0xFFFF, settings->f18);
    }
    session = net_session_get(id);
    session->f8 = 0;
    libc_memcpy(&session->fC, settings, sizeof(session->fC));
    if (settings->f2C != 0 && settings->f30 != 0) {
        result = dme_heap_calloc(&session->fC.f2C, settings->f30);
        if (result != 0) {
            return result;
        }
        libc_memcpy(session->fC.f2C, settings->f2C, settings->f30);
        session->fC.f30 = settings->f30;
    } else {
        session->fC.f2C = 0;
        session->fC.f30 = 0;
    }
    rt_address_clear(&session->f80);
    set_callbacks(session, settings->f3C, settings->f44, settings->f40, settings->f50, settings->f48, settings->f4C,
                  settings->f38, settings->f54);
    for (i = 0; i < 2; i++) {
        link = session->f94[i];
        if (link != 0) {
            link->f90 = 0;
            link->f94 = 0;
            net_clock_get(link->f20);
            net_clock_get(link->f28);
            link->f30 = settings->f1C;
            link->f3C = 0;
            net_clock_get(link->f34);
            link->f40 = settings->f20;
            link->f44 = 0;
            dme_ring_reset(link->f54);
            dme_ring_reset(link->f6C);
        }
    }
    session->f8 = 2;
    if (session->f4 == 1) {
        link = session->f94[1];
        if (link == 0) {
            return 3;
        }
        memset(&options, 0, sizeof(options));
        options.f0 = 1;
        options.f4 = 0x248;
        result = rt_socket_create(&link->socket, any, settings->f14, &options);
        if (result != 0) {
            return result;
        }
        link->f4 = 0;
    }
    if (session->f4 < 2) {
        link = session->f94[0];
        if (link == 0) {
            return 3;
        }
        link->f10 = settings->f4.f0;
        link->f14 = settings->f4.f4;
        link->f18 = settings->fC;
        memset(&options, 0, sizeof(options));
        options.f0 = 0;
        options.f8 = 1;
        result = rt_socket_create(&link->socket, settings->f4, settings->fC, &options);
        if (result != 0) {
            return result;
        }
        link->f4 = 1;
        session->f9C = link;
    }
    if (session->f9C == 0) {
        return 3;
    }
    if (session->f0 != session->f9C->f8) {
        return 0xCB20;
    }
    return net_session_check_connected(session);
}
