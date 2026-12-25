#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/net.h"
extern void *mp_session;

typedef struct Sub80 {
    s32 w[0x20];
} Sub80;

typedef struct Info {
    Sub80 a;
    s32 x80[9];
    u16 xA4;
    u16 xA6;
    u16 xA8;
    u16 xAA;
} Info;

typedef struct Req {
    s32 state;
    s32 id;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    Info info;
    void (*cb)(s32, Info *, s32, s32);
    s32 xD0;
} Req;

typedef struct Svc {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x30];
    void *x40;
} Svc;

typedef struct Msg2 {
    Info info;
    char name[0x18];
} Msg2;

typedef struct Msg3 {
    Info info;
    u8 xAC[0x114];
    char name[0x18];
} Msg3;

typedef struct Msg6 {
    Sub80 a;
    u32 x80;
    u32 x84;
    u32 x88;
    u32 x8C;
    u32 x90;
    u32 x94;
    char name[0x18];
} Msg6;

typedef struct Msg7 {
    Info info;
    s32 xAC;
    s32 xB0;
    char name[0x18];
} Msg7;

extern void libc_memset(void *, s32, s32);
extern void net_set_last_result(s32);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 net_send_request_1_a5(u8 *, s32, s32);
extern s32 func_01EDB108(u8 *, s32, s32);
extern s32 net_send_request_1_aa(u8 *, s32, s32);
extern s32 net_send_request_1_ac(u8 *, s32, s32);
extern s32 net_send_request_1_b0(u8 *, s32, s32);
extern s32 net_send_request_1_b2(u8 *, s32, s32);
extern void func_01EDB388(void *);
extern void func_L00_0076D1D0(void *, Req *);
extern void func_L00_0076DEA0(Req *, char *);
extern void func_L00_0076E478(Req *, s32);
extern u8 D_0015D588[];
extern u8 D_0015D5B0[];
extern u8 D_0015D5D8[];
extern u8 D_0015D600[];
extern u8 D_0015D628[];
extern u8 D_0015D750[];

/* Advances one file request: states 2 to 7 build and send the close, create, delete, download,
   list or upload message, states 8 to 13 wait with a timeout, and state 1 fires any remaining
   callback and frees the record. */
s32 func_L00_0076D320(Req *request)
{
    Svc *service = mp_session;
    void *pool = service->x40;
    s32 s;
    union {
        Msg2 m2;
        Msg6 m6;
        Msg7 m7;
    } u;
    Msg3 m3;

    switch (request->state) {
    case 0:
        break;
    case 1:
        if (request->cb != NULL) {
            request->cb(request->id, &request->info, request->x10, request->xD0);
            request->cb = NULL;
        }
        func_L00_0076D1D0(pool, request);
        break;
    case 2: {

        libc_memset(&u.m2, 0, sizeof(u.m2));
        u.m2.info = request->info;
        func_L00_0076DEA0(request, u.m2.name);
        s = net_send_request_1_aa((u8 *)&u.m2, (s32)D_0015D5D8, 0);
        net_set_last_result(s);
        if (s != 0) {
            request->x10 = 1;
            if (request->x8 != 0) {
                func_L00_0076E478(request, 2);
            }
        } else {
            func_L00_0076E478(request, 8);
        }
        break;
    }
    case 3: {

        libc_memset(&m3, 0, sizeof(m3));
        m3.info = request->info;
        func_01EDB388(m3.xAC);
        m3.info.xA8 = (m3.info.xA8 | 3) & ~4;
        m3.info.xA6 = (m3.info.xA6 | 3) & ~4;
        m3.info.xA4 = (m3.info.xA4 | 3) & ~4;
        func_L00_0076DEA0(request, m3.name);
        s = net_send_request_1_a5((u8 *)&m3, (s32)D_0015D588, 0);
        net_set_last_result(s);
        if (s != 0) {
            request->x10 = 1;
            if (request->x8 != 0) {
                func_L00_0076E478(request, 3);
            }
        } else {
            func_L00_0076E478(request, 9);
        }
        break;
    }
    case 4: {

        libc_memset(&u.m2, 0, sizeof(u.m2));
        u.m2.info = request->info;
        func_L00_0076DEA0(request, u.m2.name);
        s = net_send_request_1_b0((u8 *)&u.m2, (s32)D_0015D750, 0);
        net_set_last_result(s);
        if (s != 0) {
            request->x10 = 1;
            if (request->x8 != 0) {
                func_L00_0076E478(request, 4);
            }
        } else {
            func_L00_0076E478(request, 0xA);
        }
        break;
    }
    case 5: {

        libc_memset(&u.m2, 0, sizeof(u.m2));
        u.m2.info = request->info;
        func_L00_0076DEA0(request, u.m2.name);
        s = net_send_request_1_ac((u8 *)&u.m2, (s32)D_0015D600, 0);
        net_set_last_result(s);
        if (s != 0) {
            request->x10 = 1;
            if (request->x8 != 0) {
                func_L00_0076E478(request, 5);
            }
        } else {
            func_L00_0076E478(request, 0xB);
        }
        break;
    }
    case 6: {

        libc_memset(&u.m6, 0, sizeof(u.m6));
        u.m6.a = request->info.a;
        u.m6.x94 = 0x100;
        u.m6.x88 = 0xFFFFFFFF;
        u.m6.x84 = 0x0FFFFFFF;
        u.m6.x80 = 0;
        u.m6.x90 = 0;
        func_L00_0076DEA0(request, u.m6.name);
        s = net_send_request_1_b2((u8 *)&u.m6, (s32)D_0015D628, 0);
        net_set_last_result(s);
        if (s != 0) {
            request->x10 = 1;
            if (request->x8 != 0) {
                func_L00_0076E478(request, 6);
            }
        } else {
            func_L00_0076E478(request, 0xC);
        }
        break;
    }
    case 7: {

        libc_memset(&u.m7, 0, sizeof(u.m7));
        u.m7.info = request->info;
        u.m7.xAC = request->x14;
        u.m7.xB0 = request->x18;
        func_L00_0076DEA0(request, u.m7.name);
        s = func_01EDB108((u8 *)&u.m7, (s32)D_0015D5B0, 0);
        net_set_last_result(s);
        if (s != 0) {
            request->x10 = 1;
            if (request->x8 != 0) {
                func_L00_0076E478(request, 7);
            }
        } else {
            func_L00_0076E478(request, 0xD);
        }
        break;
    }
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        if ((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - request->xC > service->xC) {
            request->x10 = 2;
            if (request->x8 != 0) {
                switch (request->state) {
                case 9:
                    func_L00_0076E478(request, 3);
                    break;
                case 10:
                    func_L00_0076E478(request, 4);
                    break;
                case 11:
                    func_L00_0076E478(request, 5);
                    break;
                case 13:
                    func_L00_0076E478(request, 7);
                    break;
                case 8:
                    func_L00_0076E478(request, 2);
                    break;
                }
            } else {
                func_L00_0076E478(request, 1);
            }
        }
        break;
    }
    return 1;
}
